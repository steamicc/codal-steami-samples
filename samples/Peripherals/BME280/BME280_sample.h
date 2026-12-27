#pragma once

#include "BME280.h"
#include "STeaMi.h"

#ifndef SAMPLE_MAIN
    #define SAMPLE_MAIN Bme280Sample
#endif

void Bme280Sample(codal::STeaMi& steami);
