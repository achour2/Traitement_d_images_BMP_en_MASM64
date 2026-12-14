; ============================================================
; Luminosite - MASM64 (convention d'appel Windows x64)
;
; Prototype C++ :
;   extern "C" int Luminosite(std::uint8_t* pixels, std::uint32_t largeur,
;                             std::uint32_t hauteur, std::uint32_t stride,
;                             std::uint32_t bpp, std::int32_t delta);
;
; A l'entree :
;   RCX = pixels  (bytes.data() + pixelOffset)
;   EDX = largeur
;   R8D = hauteur
;   R9D = stride  (octets par ligne, padding compris)
;   [RSP+40] = bpp    (5e parametre : adresse retour 8 + zone fantome 32)
;   [RSP+48] = delta  (6e parametre)
;
; Formule : composante = clamp(composante + delta, 0, 255)
;           delta doit etre compris entre -100 et +100.
; Retour  : EAX = 1 si OK, 0 si parametres invalides (rien n'est modifie).
; L'alpha (32 bits) et le padding de fin de ligne ne sont pas modifies.
;
; Registres :
;   rcx  = pixel courant        edx  = largeur
;   r8d  = lignes restantes     r9   = padding (stride - largeur * bpp)
;   r10d = bpp                  r11d = colonnes restantes
;   esi  = delta                eax  = registre de travail
;   rsi est non volatil -> push / pop
; ============================================================

; ------------------------------------------------------------
; Macro : composante = clamp(composante + delta, 0, 255)
;   RCX = pixel courant, ESI = delta, EAX = registre de travail
;   off : 0 = B, 1 = G, 2 = R
; (une macro peut se placer avant .code : elle ne genere pas de code)
; ------------------------------------------------------------
AJUSTER MACRO off
    LOCAL testHaut, ecrire
    movzx eax, BYTE PTR [rcx + off]     ; lire l'octet sans signe
    add   eax, esi                      ; peut devenir < 0 ou > 255
    cmp   eax, 0
    jge   testHaut
    xor   eax, eax                      ; trop bas  -> 0
    jmp   ecrire
testHaut:
    cmp   eax, 255
    jle   ecrire
    mov   eax, 255                      ; trop haut -> 255
ecrire:
    mov   BYTE PTR [rcx + off], al
ENDM

.code

Luminosite PROC
    mov  r10d, DWORD PTR [rsp + 40]     ; r10d = bpp   (lu AVANT le push)
    mov  r11d, DWORD PTR [rsp + 48]     ; r11d = delta (provisoire)
    push rsi
    mov  esi, r11d                      ; esi = delta

    ; --- verification des parametres ---
    test edx, edx
    jle  erreur                         ; largeur <= 0
    test r8d, r8d
    jle  erreur                         ; hauteur <= 0
    cmp  r10d, 3
    jl   erreur                         ; bpp < 3
    cmp  esi, -100
    jl   erreur                         ; delta < -100
    cmp  esi, 100
    jg   erreur                         ; delta > +100

    ; --- padding = stride - largeur * bpp ---
    mov  eax, edx
    imul eax, r10d                      ; eax = largeur * bpp
    sub  r9d, eax                       ; r9d = padding

ligne:
    mov  r11d, edx                      ; colonnes restantes = largeur

pixel:
    AJUSTER 0                           ; B
    AJUSTER 1                           ; G
    AJUSTER 2                           ; R
    add  rcx, r10                       ; pixel suivant (+ bpp octets)
    dec  r11d
    jnz  pixel

    add  rcx, r9                        ; sauter le padding
    dec  r8d
    jnz  ligne

    mov  eax, 1                         ; succes
    pop  rsi
    ret

erreur:
    xor  eax, eax                       ; echec
    pop  rsi
    ret
Luminosite ENDP

END