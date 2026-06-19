BM_FIFO2SERIAL_BIO_START:
/* Set gpio mask (output bits at gpios[7:0]). */
addi x26, x0, 0xff
/* Set all active gpios as output. */
mv x24, x26
/* Set no gpios as input. */
mv x24, x0

_process_start:
/* Clear all GPIOs. */
mv x23, x0
/* Read from FIFO1 (blocks until a value is available). */
mv x5, x17

/* Byte loop (4 iterations): stream each of the 4 bytes. */
addi x6, x0, 4
_stream_byte:
mv x22, x5
mv x23, x5
/* Hold until next quantum */
mv x0, x20
srli x5, x5, 8
addi x6, x6, -1
bnez x6, _stream_byte
/* End byte loop */

/* Return to idle for next bit */
j _process_start
