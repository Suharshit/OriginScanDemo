#include "tinykv.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

void kv_init(kv_store *store)
{
    memset(store, 0, sizeof(*store));
}

char *kv_trim(char *s)
{
    char *end;

    while (isspace((unsigned char)*s))
        s++;
    if (*s == '\0')
        return s;
    end = s + strlen(s) - 1;
    while (end > s && isspace((unsigned char)*end))
        end--;
    end[1] = '\0';
    return s;
}

size_t kv_copy(char *dst, size_t dst_size, const char *src)
{
    size_t n = 0;

    if (dst_size == 0)
        return 0;
    while (src[n] != '\0' && n < dst_size - 1) {
        dst[n] = src[n];
        n++;
    }
    dst[n] = '\0';
    return n;
}

int kv_parse_line(kv_store *store, const char *line)
{
    char buf[KV_KEY_MAX + KV_VALUE_MAX + 4];
    char *eq, *key, *value;

    if (kv_copy(buf, sizeof(buf), line) == sizeof(buf) - 1)
        return -1; /* line too long */
    key = kv_trim(buf);
    if (*key == '\0' || *key == '#')
        return 0;
    eq = strchr(key, '=');
    if (eq == NULL || store->count >= KV_MAX_ENTRIES)
        return -1;
    *eq = '\0';
    key = kv_trim(key);
    value = kv_trim(eq + 1);
    if (*key == '\0')
        return -1;
    kv_copy(store->entries[store->count].key, KV_KEY_MAX, key);
    kv_copy(store->entries[store->count].value, KV_VALUE_MAX, value);
    store->count++;
    return 0;
}

const char *kv_get(const kv_store *store, const char *key)
{
    size_t i;

    for (i = 0; i < store->count; i++) {
        if (strcmp(store->entries[i].key, key) == 0)
            return store->entries[i].value;
    }
    return NULL;
}

void kv_unescape(char *dst, const char *src)
{
    char tmp[KV_VALUE_MAX];
    size_t i = 0;
    unsigned int byte;

    while (*src) {
        if (*src == '\\' && src[1]) {
            src++;
            switch (*src) {
            case 'n':
                tmp[i++] = '\n';
                break;
            case 't':
                tmp[i++] = '\t';
                break;
            case 'x':
                sscanf(src + 1, "%2x", &byte);
                tmp[i++] = (char)byte;
                src += 2;
                break;
            default:
                tmp[i++] = *src;
            }
        } else {
            tmp[i++] = *src;
        }
        src++;
    }
    tmp[i] = '\0';
    strcpy(dst, tmp);
}
