/* tinykv: a tiny "key = value" config parser in C.
 *
 * Demo project for OriginScan (https://github.com/Suharshit/OriginScan): pull requests
 * here are reviewed by the OriginScan GitHub Action.
 */
#ifndef TINYKV_H
#define TINYKV_H

#include <stddef.h>

#define KV_MAX_ENTRIES 64
#define KV_KEY_MAX 32
#define KV_VALUE_MAX 128

typedef struct {
    char key[KV_KEY_MAX];
    char value[KV_VALUE_MAX];
} kv_entry;

typedef struct {
    kv_entry entries[KV_MAX_ENTRIES];
    size_t count;
} kv_store;

/* Empty the store. */
void kv_init(kv_store *store);

/* Strip leading and trailing spaces in place; returns the start of the text. */
char *kv_trim(char *s);

/* Copy at most dst_size - 1 bytes of src into dst and always terminate it.
 * Returns the number of bytes copied. */
size_t kv_copy(char *dst, size_t dst_size, const char *src);

/* Parse one "key = value" line into the store. Blank lines and lines starting with
 * '#' are ignored. Returns 0 on success, -1 on a malformed line or a full store. */
int kv_parse_line(kv_store *store, const char *line);

/* Decode \n, \t, \\ and \xHH escapes in a value from src into dst. */
void kv_unescape(char *dst, const char *src);

/* Look up a key; returns its value or NULL. */
const char *kv_get(const kv_store *store, const char *key);

#endif
