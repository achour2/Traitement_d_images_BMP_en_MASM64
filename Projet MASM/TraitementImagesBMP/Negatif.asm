
;
; A l'entree :
;   RCX = pixels  (bytes.data() + pixelOffset)
;   EDX = largeur
;   R8D = hauteur
;   R9D = stride  (octets par ligne, padding compris)
;   [RSP+40] = bpp 

;
; Registres :
;   rcx  = pixel courant        edx  = largeur
;   r8d  = lignes restantes     r9   = padding (stride - largeur * bpp)
;   r10d = bpp                  r11d = colonnes restantes

.code

Negatif PROC
    mov  r10d, DWORD PTR [rsp + 40]     ; r10d = bpp

    ; --- verification des parametres ---
    test edx, edx
    jle  fin                            ; largeur <= 0
    test r8d, r8d
    jle  fin                            ; hauteur <= 0
    cmp  r10d, 3
    jl   fin                            ; bpp < 3

    ; --- padding = stride - largeur * bpp ---
    mov  eax, edx
    imul eax, r10d                      ; eax = largeur * bpp
    sub  r9d, eax                       ; r9d = padding

ligne:
    mov  r11d, edx                      ; colonnes restantes = largeur

pixel:
    xor  BYTE PTR [rcx],     0FFh       ; B = 255 - B
    xor  BYTE PTR [rcx + 1], 0FFh       ; G = 255 - G
    xor  BYTE PTR [rcx + 2], 0FFh       ; R = 255 - R
    add  rcx, r10                       ; pixel suivant (+ bpp octets)
    dec  r11d
    jnz  pixel

    add  rcx, r9                        ; sauter le padding
    dec  r8d
    jnz  ligne

fin:
    ret
Negatif ENDP

END