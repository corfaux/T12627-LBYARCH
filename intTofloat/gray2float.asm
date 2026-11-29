; imgCvtGrayInttoFloat: converts a grayscale image from uint8 (0-255) to single-precision float (0.0-1.0)
; Ratio and proportion:  f / i = 1 / 255   ->   f = i / 255
;
; C prototype
;   extern void imgCvtGrayInttoFloat(int height, int width, const uint8_t *intImg, float *floatImg);
;
; Parameter passing:
;   1st: int      height     -> ECX (how many rows does the image have?)
;   2nd: int      width      -> EDX (how many pixels per row?)
;   3rd: uint8_t* intImg     -> R8  (address of the array of pixels)
;   4th: float*   floatImg   -> R9  (where to write the converted pixels)
; This function returns nothing: the result is written through the pointer in R9.
;
; Registers used: RAX, R10, R11, XMM0, XMM1 (plus the parameter registers).

section .data
F255 dd 255.0                   ; divisor: f = i / 255

section .text
bits 64
default rel                     ; address F255 relative to RIP
global imgCvtGrayInttoFloat

imgCvtGrayInttoFloat:
    mov eax, ecx                ; eax = height (1st param, int)
    imul eax, edx               ; eax = height * width = number of pixels (2nd param, int)
                                
    test eax, eax
    jz CVT_DONE                 ; empty image: nothing to convert

    movss xmm1, [F255]          ; xmm1 = 255.0
    xor r11d, r11d              ; r11 = pixel index i = 0
CVT_LOOP:
    movzx r10d, byte [r8 + r11] ; load one uint8 pixel from the 3rd param (zero-extended)
    cvtsi2ss xmm0, r10d         ; integer -> single float
    divss xmm0, xmm1            ; f = i / 255
    movss [r9 + r11*4], xmm0    ; store the float pixel through the 4th param
    inc r11
    cmp r11, rax
    jb CVT_LOOP
CVT_DONE:
    ret