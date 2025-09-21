.text
.global load_exclusive
.type load_exclusive, %function

load_exclusive:
    ldxr x0, [x0]
    ret

.global store_exclusive
.type store_exclusive, %function

store_exclusive:
    stxr w2, x0, [x1]
    mov w0, w2
    ret

