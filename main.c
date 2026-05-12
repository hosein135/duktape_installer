#include <stdio.h>
#include <stdlib.h>
#include "duktape.h"

/* 
 * This is a "Native Function". 
 * When you call print() in JS, it executes this C code.
 */
static duk_ret_t native_print(duk_context *ctx) {
    if (duk_is_string(ctx, 0)) {
        printf("%s\n", duk_get_string(ctx, 0));
    } else {
        printf("%s\n", duk_safe_to_string(ctx, 0));
    }
    return 0; /* Number of return values on stack */
}

int main(int argc, char *argv[]) {
    // 1. Create the Duktape heap/context
    duk_context *ctx = duk_create_heap_default();
    if (!ctx) {
        printf("Failed to create a Duktape heap.\n");
        return 1;
    }

    // 2. Register our C "print" function into the Global JS object
    duk_push_c_function(ctx, native_print, 1 /* one argument: the string to print */);
    duk_put_global_string(ctx, "print");

    // 3. Read the logic.js file
    FILE *f = fopen("logic.js", "rb");
    if (!f) {
        printf("Error: Could not open logic.js. Make sure it is in the same folder!\n");
        duk_destroy_heap(ctx);
        return 1;
    }

    fseek(f, 0, SEEK_END);
    long fsize = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *js_code = malloc(fsize + 1);
    fread(js_code, fsize, 1, f);
    fclose(f);
    js_code[fsize] = 0;

    // 4. Execute the JS code
    // duk_peval_string returns 0 on success
    if (duk_peval_string(ctx, js_code) != 0) {
        /* If there's an error (like a syntax error in JS), print it */
        printf("JS Error: %s\n", duk_safe_to_string(ctx, -1));
    }

    // 5. Cleanup
    free(js_code);
    duk_destroy_heap(ctx);

    return 0;
}