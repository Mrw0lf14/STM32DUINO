/*
 *******************************************************************************
 * Copyright (c) 2020, STMicroelectronics
 * All rights reserved.
 *
 * This software component is licensed by ST under BSD 3-Clause license,
 * the "License"; You may not use this file except in compliance with the
 * License. You may obtain a copy of the License at:
 *                        opensource.org/licenses/BSD-3-Clause
 *
 *******************************************************************************
 */
#ifndef _PINS_ARDUINO_ANALOG_H_
#define _PINS_ARDUINO_ANALOG_H_
#include "variant.h"
#include "PinNames.h"

/*
 * Pin number Analog base
 * To check if a pin number is an analog pin:
 * ((p & PNUM_ANALOG_BASE) == PNUM_ANALOG_BASE)
 * if true then p is an analog pin number
 * else not
 */
#define PNUM_ANALOG_BASE    0xC0
/*
 * Pin number Analog index
 * allows to retrieve the pin number index of an analog pin
 * in the analogInputPin[] array:
 * analogInputPin[p & PNUM_ANALOG_INDEX]
 */
#define PNUM_ANALOG_INDEX   0x3F

/* Arduino analog pins */
#ifndef NUM_ANALOG_INPUTS
  #define NUM_ANALOG_INPUTS 0
#endif

/* Analog internal pin numbers follow the analog pin number */
#define NUM_ANALOG_INTERNAL_FIRST (PNUM_ANALOG_BASE + NUM_ANALOG_INPUTS)

/* ADC internal channels (not a pins) */
/* Only used for analogRead() */
#if defined(ADC_CHANNEL_TEMPSENSOR) || defined(ADC_CHANNEL_TEMPSENSOR_ADC1)
  #define ATEMP        (NUM_ANALOG_INTERNAL_FIRST)
#endif
#ifdef ADC_CHANNEL_VREFINT
  #define AVREF        (NUM_ANALOG_INTERNAL_FIRST + 1)
#endif
#ifdef ADC_CHANNEL_VBAT
  #define AVBAT        (NUM_ANALOG_INTERNAL_FIRST + 2)
#endif
#if defined(ADC5) && defined(ADC_CHANNEL_TEMPSENSOR_ADC5)
  #define ATEMP_ADC5   (NUM_ANALOG_INTERNAL_FIRST + 3)
#endif

/* If NUM_ANALOG_INPUTS is not defined there is no analog pins defined. */
/* Anyway ADC internal channels are always available. */
#if NUM_ANALOG_INPUTS > 0
#define PIN_A0       PNUM_ANALOG_BASE
#if NUM_ANALOG_INPUTS > 1
  #define PIN_A1      (PIN_A0 + 1)
#endif
#if NUM_ANALOG_INPUTS > 2
  #define PIN_A2      (PIN_A1 + 1)
#endif
#if NUM_ANALOG_INPUTS > 3
  #define PIN_A3      (PIN_A2 + 1)
#endif
#if NUM_ANALOG_INPUTS > 4
  #define PIN_A4      (PIN_A3 + 1)
#endif
#if NUM_ANALOG_INPUTS > 5
  #define PIN_A5      (PIN_A4 + 1)
#endif
#if NUM_ANALOG_INPUTS > 6
  #define PIN_A6      (PIN_A5 + 1)
#endif
#if NUM_ANALOG_INPUTS > 7
  #define PIN_A7      (PIN_A6 + 1)
#endif
#if NUM_ANALOG_INPUTS > 8
  #define PIN_A8      (PIN_A7 + 1)
#endif
#if NUM_ANALOG_INPUTS > 9
  #define PIN_A9      (PIN_A8 + 1)
#endif
#if NUM_ANALOG_INPUTS > 10
  #define PIN_A10      (PIN_A9 + 1)
#endif
#if NUM_ANALOG_INPUTS > 11
  #define PIN_A11      (PIN_A10 + 1)
#endif
#if NUM_ANALOG_INPUTS > 12
  #define PIN_A12      (PIN_A11 + 1)
#endif
#if NUM_ANALOG_INPUTS > 13
  #define PIN_A13      (PIN_A12 + 1)
#endif
#if NUM_ANALOG_INPUTS > 14
  #define PIN_A14      (PIN_A13 + 1)
#endif
#if NUM_ANALOG_INPUTS > 15
  #define PIN_A15      (PIN_A14 + 1)
#endif

enum {
  A1 = PIN_A13
#if NUM_ANALOG_INPUTS > 1
  , A2 = PIN_A0
#endif
#if NUM_ANALOG_INPUTS > 2
  , A3 = PIN_A9
#endif
#if NUM_ANALOG_INPUTS > 3
  , A4 = PIN_A8
#endif
#if NUM_ANALOG_INPUTS > 4
  , A5 = PIN_A15
#endif
#if NUM_ANALOG_INPUTS > 5
  , A6 = PIN_A14
#endif
#if NUM_ANALOG_INPUTS > 6
  , A7 = PIN_A7
#endif
#if NUM_ANALOG_INPUTS > 7
  , A8 = PIN_A6
#endif
#if NUM_ANALOG_INPUTS > 8
  , A9 = PIN_A5
#endif
#if NUM_ANALOG_INPUTS > 9
  , A10 = PIN_A4
#endif
};
#define MAX_ANALOG_INPUTS 64
#else
#define MAX_ANALOG_INPUTS 0
#endif /* NUM_ANALOG_INPUTS > 0 */

#endif /*_PINS_ARDUINO_ANALOG_H_*/
