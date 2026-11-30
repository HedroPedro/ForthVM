#include "main.h"

int main(int argc, const char *argv[]) {
    chunk_t chk;
    chunk_init(&chk);

    chunk_write(&chk, OP_NOP);
    chunk_write(&chk, OP_ADD);
    chunk_write(&chk, APPEND_VALUE(OP_PUSH, 2047));

    disassemble_chunk(&chk, "demo");

    chunk_free(&chk);
}
