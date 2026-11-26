/*
 * log.h
 *
 *  Created on: May 6, 2026
 *      Author: R
 */

#ifndef SRC_LOG_H_
#define SRC_LOG_H_

#include <stdio.h>
#include "obd2.h"

#define PRINT_LEVEL(L, ...)  do { if (OBD2.PrintLevel > L) printf(__VA_ARGS__); } while(0)

#define PRINT_ERROR(...)  do { if (OBD2.PrintLevel > 0) {printf("\e[31m"); printf(__VA_ARGS__);} } while(0)
#define PRINT_WARN(...)   do { if (OBD2.PrintLevel > 0) {printf("\e[33m"); printf(__VA_ARGS__);} } while(0)
#define PRINT_INFO(...)   do { if (OBD2.PrintLevel > 1) {printf("\e[37m"); printf(__VA_ARGS__);} } while(0)
#define PRINT_TRACE(...)  PRINT_LEVEL(2, __VA_ARGS__)
#define PRINT_DEBUG(...)  PRINT_LEVEL(3, __VA_ARGS__)


#endif /* SRC_LOG_H_ */
