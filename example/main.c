#include <stdio.h>

#define XPIR_STRIP_PREFIXES
#include "xpir/format.h"
#include "xpir/print.h"

int main(void) {
    String s = format("Hello, {}!", "world");
    println("{}", s);

    return 0;
}