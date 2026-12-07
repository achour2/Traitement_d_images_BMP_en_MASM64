OPTION CASEMAP:NONE
.code
PUBLIC SymetrieHorizontale
SymetrieHorizontale PROC
    ; Sauvegarder les registres non volatils utilisés.
    push rbx
    push rsi
    push rdi
    push r12
    push r13
    push r14
    push r15
    mov rbx, rcx
    mov esi, edx
    mov edi, r8d
    mov r12d, r9d
    mov r13d, DWORD PTR [rsp+60h] ; argument 5 après les sept push
    xor r14d, r14d               ; y
RowLoop:
    cmp r14d, edi
    jae Done
    xor r15d, r15d               ; x
    mov r10d, esi
    shr r10d, 1
PixelLoop:
    cmp r15d, r10d
    jae NextRow
    mov eax, r14d
    imul eax, r12d
    movsxd r11, eax              ; début de ligne
    mov eax, r15d
    imul eax, r13d
    movsxd r8, eax
    add r8, r11                  ; position du pixel gauche
    mov eax, esi
    dec eax
    sub eax, r15d
    imul eax, r13d
    movsxd r9, eax
    add r9, r11                  ; position du pixel droit
    xor ecx, ecx                 ; octet du pixel
ByteLoop:
    cmp ecx, r13d
    jae NextPixel
    mov al, BYTE PTR [rbx+r8]
    mov dl, BYTE PTR [rbx+r9]
    mov BYTE PTR [rbx+r8], dl
    mov BYTE PTR [rbx+r9], al
    inc r8
    inc r9
    inc ecx
    jmp ByteLoop
NextPixel:
    inc r15d
    jmp PixelLoop
NextRow:
    inc r14d
    jmp RowLoop
Done:
    pop r15
    pop r14
    pop r13
    pop r12
    pop rdi
    pop rsi
    pop rbx
    ret
SymetrieHorizontale ENDP
END
