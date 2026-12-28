// Written for Root. Several of these projects count on new memory being empty, which it often is, but not always.
#pragma once
#include <cstdlib>
#include <new>
#define ROOT_ZEROED \
    static void* operator new (std::size_t size)   { if (void* p = std::calloc (1, size)) return p; throw std::bad_alloc(); } \
    static void operator delete (void* p) noexcept { std::free (p); }
