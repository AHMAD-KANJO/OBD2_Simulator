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

#define PRINT_ERROR(...)  do { if (OBD2.PrintLevel > 0) printf(__VA_ARGS__); } while(0)
#define PRINT_WARN(...)   do { if (OBD2.PrintLevel > 0) printf(__VA_ARGS__); } while(0)
#define PRINT_INFO(...)   do { if (OBD2.PrintLevel > 1) printf(__VA_ARGS__); } while(0)
#define PRINT_DEBUG(...)  do { if (OBD2.PrintLevel > 2) printf(__VA_ARGS__); } while(0)


#endif /* SRC_LOG_H_ */
