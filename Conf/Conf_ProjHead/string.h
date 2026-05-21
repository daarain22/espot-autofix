#ifndef STUB_STRING_H
#define STUB_STRING_H

#if defined(DEM_TYPES_H) || defined(DEM_EVMEMBASE_H) || defined(RBA_CAN_H) || defined (_DET_H)
#warning "string.h is not supported by hightec compiler delivery! This is just a stub which will be removed in future"
#else
#error "This stub is not for you: string.h is not supported by hightec compiler delivery!"
#endif

extern void* memset(void* ptr, int a, int b);
extern void* memcpy (void* dest, const void* src, int bytesize);
#endif