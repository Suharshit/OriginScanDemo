#include "tinykv.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    kv_store s;
    char line[] = "  name =  tinykv  ";

    kv_init(&s);
    assert(kv_parse_line(&s, "# comment") == 0);
    assert(kv_parse_line(&s, "") == 0);
    assert(kv_parse_line(&s, line) == 0);
    assert(kv_parse_line(&s, "port=8080") == 0);
    assert(kv_parse_line(&s, "no equals sign") == -1);
    assert(strcmp(kv_get(&s, "name"), "tinykv") == 0);
    assert(strcmp(kv_get(&s, "port"), "8080") == 0);
    assert(kv_get(&s, "missing") == NULL);
    puts("ok");
    return 0;
}
