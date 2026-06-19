BM_FIFO2SERIAL_BIO_START:
/* Set gpio mask (only one output bit at gpio[0]). */
addi x26, x0, 1
/* Set gpio[0] as output. */
addi x24, x0, 1
/* Set no gpios as input. */
mv x24, x0

_process_start:
/* Set gpio[0] high (UART always idles high). */
addi x22, x0, 1
/* Read from FIFO1 (blocks until a value is available). */
mv x5, x17

/* Byte loop (4 iterations): stream each of the 4 bytes. */
addi x6, x0, 4
_stream_byte:
/* Frame the byte with a starting 0 and ending 1 bit. */
andi x7, x5, 0xff
slli x7, x7, 1
addi x7, x7, 1

/* Bit loop (10 iterations): stream each bit of the byte and frame. */
addi x8, x0, 10
_stream_bit:
addi x8, x8, -1
srl x9, x7, x8
mv x22, x9
/* TODO: hold bit using cycle count */
bnez x8, _stream_bit
/* End bit loop */

addi x6, x6, -1
bnez x6, _stream_byte
/* End byte loop */

/* Return to idle for next bit */
j _process_start
