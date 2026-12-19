/**
 * @file glibc_compat.c
 * @brief Compatibility shims for prebuilt Raspberry_Pi libs on old sysroots
 *
 * Prebuilt libMNN.a / libSDL2.a / libasound.so for the Linux boards target a
 * newer glibc (e.g. 2.38 on RDK X5) than some cross-compile sysroots (glibc
 * 2.17 / 2.28). When building against such an older sysroot, provide local
 * ABI-compatible definitions for the missing symbols.
 */

#include <features.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#if defined(__GLIBC__) && !__GLIBC_PREREQ(2, 32)
/* Referenced by libMNN.a (glibc >= 2.32). 0 = not single-threaded. */
__attribute__((visibility("hidden"))) char __libc_single_threaded = 0;
#endif

#if defined(__GLIBC__) && !__GLIBC_PREREQ(2, 38)
/* Referenced by libSDL2.a (built against glibc 2.38). Hidden so the target
 * board's own glibc symbols keep their standard behavior where present. */
__attribute__((visibility("hidden"))) size_t strlcpy(char *dst, const char *src, size_t size) {
    size_t len = strlen(src);
    if (size > 0) {
        size_t copy = len < size - 1 ? len : size - 1;
        memcpy(dst, src, copy);
        dst[copy] = '\0';
    }
    return len;
}

__attribute__((visibility("hidden"))) size_t strlcat(char *dst, const char *src, size_t size) {
    size_t dlen = 0;
    while (dlen < size && dst[dlen] != '\0') {
        dlen++;
    }
    size_t slen = strlen(src);
    if (dlen == size) {
        return size + slen;
    }
    if (slen < size - dlen) {
        memcpy(dst + dlen, src, slen + 1);
    } else {
        memcpy(dst + dlen, src, size - dlen - 1);
        dst[size - 1] = '\0';
    }
    return dlen + slen;
}

__attribute__((visibility("hidden"))) size_t wcslcpy(wchar_t *dst, const wchar_t *src, size_t size) {
    size_t len = wcslen(src);
    if (size > 0) {
        size_t copy = len < size - 1 ? len : size - 1;
        wmemcpy(dst, src, copy);
        dst[copy] = L'\0';
    }
    return len;
}

__attribute__((visibility("hidden"))) size_t wcslcat(wchar_t *dst, const wchar_t *src, size_t size) {
    size_t dlen = 0;
    while (dlen < size && dst[dlen] != L'\0') {
        dlen++;
    }
    size_t slen = wcslen(src);
    if (dlen == size) {
        return size + slen;
    }
    if (slen < size - dlen) {
        wmemcpy(dst + dlen, src, slen + 1);
    } else {
        wmemcpy(dst + dlen, src, size - dlen - 1);
        dst[size - 1] = L'\0';
    }
    return dlen + slen;
}

__attribute__((visibility("hidden"))) int __isoc23_vsscanf(const char *str, const char *format, va_list ap) {
    return vsscanf(str, format, ap);
}

__attribute__((visibility("hidden"))) int __isoc23_sscanf(const char *str, const char *format, ...) {
    va_list ap;
    va_start(ap, format);
    int ret = vsscanf(str, format, ap);
    va_end(ap);
    return ret;
}

__attribute__((visibility("hidden"))) long __isoc23_strtol(const char *nptr, char **endptr, int base) {
    return strtol(nptr, endptr, base);
}

__attribute__((visibility("hidden"))) unsigned long __isoc23_strtoul(const char *nptr, char **endptr, int base) {
    return strtoul(nptr, endptr, base);
}

__attribute__((visibility("hidden"))) long long __isoc23_strtoll(const char *nptr, char **endptr, int base) {
    return strtoll(nptr, endptr, base);
}

__attribute__((visibility("hidden"))) unsigned long long __isoc23_strtoull(const char *nptr, char **endptr, int base) {
    return strtoull(nptr, endptr, base);
}
#endif
