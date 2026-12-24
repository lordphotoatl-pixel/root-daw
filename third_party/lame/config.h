/* What LAME needs to know, for every compiler Root is built with. Its own configure script isn't used. */
#pragma once
#include <limits.h>
#include <stdint.h>
#define STDC_HEADERS 1
#define HAVE_ERRNO_H 1
#define HAVE_FCNTL_H 1
#define HAVE_LIMITS_H 1
#define HAVE_STRCHR 1
#define HAVE_MEMCPY 1
#define PACKAGE "lame"
#define PROTOTYPES 1
#define USE_FAST_LOG 1
#define LAME_LIBRARY_BUILD 1
typedef double ieee754_float64_t;
typedef float  ieee754_float32_t;
