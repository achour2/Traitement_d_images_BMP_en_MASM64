;RCX=pixel
;EDX=largeur
;R8D=hauteur
;R9D=octet par ligne ert padding compris

.code

FiltreGris PROC
    mov  r10d, DWORD PTR [rsp + 40]     ; r10d = bpp (lu AVANT les push)
    push rbx
    push rsi

    ; --- verification des parametres ---
    test edx, edx
    jle  fin                            ; largeur <= 0
    test r8d, r8d
    jle  fin                            ; hauteur <= 0
    cmp  r10d, 3
    jl   fin                            ; bpp < 3

    mov  esi, edx                       ; esi = largeur (div ecrase edx)

    ; --- padding = stride - largeur * bpp ---
    mov  eax, esi
    imul eax, r10d                      ; eax = largeur * bpp
    sub  r9d, eax                       ; r9d = padding

    mov  ebx, 3                         ; diviseur

ligne:
    mov  r11d, esi                      ; colonnes restantes = largeur

pixel:
    movzx eax, BYTE PTR [rcx]           ; B
    movzx edx, BYTE PTR [rcx + 1]       ; G
    add   eax, edx
    movzx edx, BYTE PTR [rcx + 2]       ; R
    add   eax, edx                      ; eax = B + G + R (max 765)

    xor   edx, edx                      ; obligatoire avant div
    div   ebx                           ; eax = somme / 3

    mov   BYTE PTR [rcx],     al        ; B = gris
    mov   BYTE PTR [rcx + 1], al        ; G = gris
    mov   BYTE PTR [rcx + 2], al        ; R = gris

    add   rcx, r10                      ; pixel suivant (+ bpp octets)
    dec   r11d
    jnz   pixel

    add   rcx, r9                       ; sauter le padding
    dec   r8d
    jnz   ligne

fin:
    pop  rsi
    pop  rbx
    ret
FiltreGris ENDP

END