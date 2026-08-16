#pragma once
#include <esp_https_server.h>
#include "gps_certs.h"

// Small HTTPS server (port 8443) whose only job is to be a *secure context*
// so the phone browser will allow navigator.geolocation, then push fixes to
// the main firmware over the same secure origin. Avoids the HTTP GPS block.

extern double gpsLat, gpsLon;
extern bool   gpsFix;
extern String gpsTime;

static httpd_handle_t gpsHttpd = NULL;

static const char GPS_PAGE[] =
  "<!doctype html><html><head><meta charset=utf-8>"
  "<meta name=viewport content='width=device-width,initial-scale=1'>"
  "<title>DARKSEC GPS</title></head>"
  "<body style='background:#05070a;color:#39ff14;font-family:ui-monospace,monospace;padding:22px;text-align:center'>"
  "<h2 style='color:#ff2e4e'>DARKSEC &middot; GPS BRIDGE</h2>"
  "<p>Keep this tab open while wardriving.</p>"
  "<div id=s style='font-size:15px;margin-top:14px'>requesting location&hellip;</div>"
  "<div id=c style='color:#5c7080;margin-top:8px;font-size:12px'></div>"
  "<script>let n=0;navigator.geolocation.watchPosition(function(p){n++;"
  "document.getElementById('s').innerHTML='&#128205; LOCK '+p.coords.latitude.toFixed(5)+', '+p.coords.longitude.toFixed(5);"
  "document.getElementById('c').textContent='fixes sent: '+n+'  (acc '+Math.round(p.coords.accuracy)+'m)';"
  "var t=new Date().toISOString().slice(0,19).replace('T',' ');"
  "fetch('/gps?lat='+p.coords.latitude+'&lon='+p.coords.longitude+'&t='+encodeURIComponent(t));"
  "},function(e){document.getElementById('s').textContent='ERROR: '+e.message;},"
  "{enableHighAccuracy:true,maximumAge:2000,timeout:15000});</script></body></html>";

static esp_err_t gps_page_cb(httpd_req_t *req) {
  httpd_resp_set_type(req, "text/html");
  return httpd_resp_send(req, GPS_PAGE, HTTPD_RESP_USE_STRLEN);
}

static esp_err_t gps_fix_cb(httpd_req_t *req) {
  char q[192], v[32];
  size_t ql = httpd_req_get_url_query_len(req) + 1;
  if (ql > 1 && ql < sizeof(q) && httpd_req_get_url_query_str(req, q, ql) == ESP_OK) {
    if (httpd_query_key_value(q, "lat", v, sizeof(v)) == ESP_OK) gpsLat = atof(v);
    if (httpd_query_key_value(q, "lon", v, sizeof(v)) == ESP_OK) { gpsLon = atof(v); gpsFix = true; }
    if (httpd_query_key_value(q, "t", v, sizeof(v)) == ESP_OK) gpsTime = String(v);
  }
  httpd_resp_set_type(req, "application/json");
  httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", "*");
  return httpd_resp_sendstr(req, "{\"ok\":true}");
}

static void gps_https_start() {
  httpd_ssl_config_t conf = HTTPD_SSL_CONFIG_DEFAULT();
  conf.servercert     = (const uint8_t *)gps_servercert;
  conf.servercert_len = sizeof(gps_servercert);
  conf.prvtkey_pem    = (const uint8_t *)gps_prvtkey;
  conf.prvtkey_len    = sizeof(gps_prvtkey);
  conf.port_secure    = 8443;
  conf.httpd.stack_size = 10240;
  if (httpd_ssl_start(&gpsHttpd, &conf) == ESP_OK) {
    httpd_uri_t page = {}; page.uri = "/";    page.method = HTTP_GET; page.handler = gps_page_cb;
    httpd_uri_t fix  = {}; fix.uri  = "/gps"; fix.method  = HTTP_GET; fix.handler  = gps_fix_cb;
    httpd_register_uri_handler(gpsHttpd, &page);
    httpd_register_uri_handler(gpsHttpd, &fix);
  }
}
