#pragma once
#include <stdbool.h>
bool bmp280_init(void);
bool bmp280_read(float *temp_c, float *press_hpa);