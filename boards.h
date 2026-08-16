#pragma once
// Board selector. Build the T-Dongle variant with:
//   arduino-cli compile --build-property build.defines="-DDARKSEC_BOARD_TDONGLE" ...
#if defined(DARKSEC_BOARD_TDONGLE)
  #include "boards/tdongle_c5.h"
#else
  #include "boards/waveshare_c5lcd.h"
#endif
