#!/usr/bin/env bash
# Regenerate the self-signed HTTPS cert used by the GPS bridge (gpsbridge.h).
# Each build/deploy can carry its own key; the embedded pair is NOT a real
# credential - it is a local secure-context helper for 192.168.4.1:8443.
set -euo pipefail
cd "$(dirname "$0")"

openssl req -x509 -newkey rsa:2048 -sha256 -nodes \
  -keyout gps_key.pem -out gps_cert.pem -days 3650 \
  -subj "/O=DARKSEC/CN=192.168.4.1" \
  -addext "subjectAltName=IP:192.168.4.1" 2>/dev/null

python3 - <<'PY'
import os
HERE = os.path.dirname(os.path.abspath(__file__))

def pem_to_c(path):
    with open(os.path.join(HERE, path)) as f:
        return "\n".join(f'  "{l}\\n"' for l in f.read().strip().splitlines())

cert = pem_to_c("gps_cert.pem")
key = pem_to_c("gps_key.pem")
with open(os.path.join(HERE, "gps_certs.h"), "w") as f:
    f.write("#pragma once\nstatic const char gps_servercert[] =\n" + cert + "\n;\nstatic const char gps_prvtkey[] =\n" + key + "\n;\n")
print("wrote gps_certs.h")
PY
