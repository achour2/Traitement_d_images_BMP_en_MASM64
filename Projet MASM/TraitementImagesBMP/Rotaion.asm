.code

; void Rotation180(unsigned char* data, int width, int height)
; Convention d'appel Windows x64 :
;   RCX = pointeur vers les donnees de l'image (BGR 24 bits, alignement 4 octets)
;   EDX = largeur de l'image en pixels (width)
;   R8D = hauteur de l'image en pixels (height)

Rotation PROC
    ; Sauvegarde des registres non volatils utilises
    push rbx
    push rsi
    push rdi

    ; Verification des dimensions (largeur <= 0 ou hauteur <= 0)
    cmp edx, 0
    jle fin
    cmp r8d, 0
    jle fin

    ; Calcul du stride (taille d'une ligne en octets alignee sur 4 octets)
    ; stride = ((width * 3) + 3) & ~3
    mov esi, edx
    add esi, edx
    add esi, edx            ; ESI = width * 3
    add esi, 3
    and esi, -4             ; Alignement sur un multiple de 4 octets

    ; Calcul de l'adresse du debut de la derniere ligne
    ; R9 = data + (height - 1) * stride
    mov r9d, r8d
    dec r9d
    imul r9, rsi
    add r9, rcx

boucle_lignes:
    cmp rcx, r9
    ja fin                  ; Toutes les paires de lignes ont ete traitees
    je ligne_milieu         ; Hauteur impaire : traitement de la ligne centrale

    mov edi, edx            ; Compteur de pixels par ligne (width)
    mov r10, rcx            ; Pointeur debut ligne haute (gauche -> droite)

    ; Calcul de l'offset du dernier pixel de la ligne basse : (width * 3) - 3
    mov eax, edx
    add eax, edx
    add eax, edx
    sub eax, 3

    mov r11, r9
    add r11, rax            ; Pointeur fin ligne basse (droite -> gauche)

boucle_pixels:
    ; Echange de la composante Bleue (B)
    mov al, [r10]
    mov bl, [r11]
    mov [r10], bl
    mov [r11], al

    ; Echange de la composante Verte (G)
    mov al, [r10+1]
    mov bl, [r11+1]
    mov [r10+1], bl
    mov [r11+1], al

    ; Echange de la composante Rouge (R)
    mov al, [r10+2]
    mov bl, [r11+2]
    mov [r10+2], bl
    mov [r11+2], al

    add r10, 3              ; Pixel suivant sur la ligne haute
    sub r11, 3              ; Pixel precedent sur la ligne basse

    dec edi
    jnz boucle_pixels

    add rcx, rsi            ; Ligne haute suivante
    sub r9, rsi             ; Ligne basse precedente
    jmp boucle_lignes

ligne_milieu:
    mov r10, rcx            ; Pointeur debut de la ligne centrale

    mov eax, edx
    add eax, edx
    add eax, edx
    sub eax, 3

    mov r11, rcx
    add r11, rax            ; Pointeur fin de la ligne centrale

boucle_milieu:
    cmp r10, r11
    jae fin                 ; Arret lorsque les pointeurs se rejoignent ou se croisent

    ; Echange de la composante Bleue (B)
    mov al, [r10]
    mov bl, [r11]
    mov [r10], bl
    mov [r11], al

    ; Echange de la composante Verte (G)
    mov al, [r10+1]
    mov bl, [r11+1]
    mov [r10+1], bl
    mov [r11+1], al

    ; Echange de la composante Rouge (R)
    mov al, [r10+2]
    mov bl, [r11+2]
    mov [r10+2], bl
    mov [r11+2], al

    add r10, 3
    sub r11, 3
    jmp boucle_milieu

fin:
    ; Restauration des registres non volatils
    pop rdi
    pop rsi
    pop rbx
    ret
Rotation ENDP
END
