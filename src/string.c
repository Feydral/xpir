#include <stdlib.h>
#include <string.h>

typedef struct {
    char* buf;
    size_t len;
    size_t capacity;
} String;

String xpir_string_new(void) {
    return (String) { NULL, 0, 0 };
}

String xpir_string_from(Str slice) {

}

String xpir_string_from_cstr(const char* cstr) {
    size_t len = strlen(cstr);
    char* buf = malloc(len);

    if (buf == NULL) {
        abort();
    }
    
    memcpy(buf, cstr, len);
    return (String) { buf, len, len };
}


typedef struct {
    char* ptr;
    size_t len;
} Str;

