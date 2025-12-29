; ============================================================================
; Grayscale Conversion Module - x64 Assembly (MASM)
; ============================================================================
;
; This module contains the performance-critical pixel processing code.
; It is written in Assembly because:
;   1. Pixel processing is a tight loop over millions of data points
;   2. Direct register manipulation eliminates memory access overhead
;   3. Integer arithmetic can be optimized for the specific formula
;
; Formula: Gray = (R*299 + G*587 + B*114) / 1000
; This is an integer approximation of the ITU-R BT.601 standard:
;   Gray = 0.299*R + 0.587*G + 0.114*B
;
; Calling Convention: x64 Windows fastcall
;   RCX = First parameter (pointer to pixel data)
;   RDX = Second parameter (pixel count)
;
; ============================================================================

.code

; ----------------------------------------------------------------------------
; AssemblyGrayscale
; 
; Converts an array of RGB pixels to grayscale in-place.
;
; Parameters:
;   RCX - Pointer to pixel data array (unsigned char*, BGR format)
;   RDX - Number of pixels to process (int)
;
; Returns:
;   Nothing (modifies pixel array in-place)
;
; Register Usage:
;   RSI - Base pointer to pixel data
;   RBX - Total bytes to process (pixelCount * 3)
;   RDI - Current byte index
;   R12 - Blue component / Blue term
;   R13 - Green component / Green term
;   R14 - Red component / Red term
;   R15 - Accumulated sum
;   RAX, RDX, R8 - Used for division
; ----------------------------------------------------------------------------

AssemblyGrayscale proc
    ; === Prologue: Save callee-saved registers ===
    ; These registers must be preserved across function calls in x64 Windows
    push rbx
    push rsi
    push rdi
    push r12
    push r13
    push r14
    push r15

    ; === Initialization ===
    mov rsi, rcx           ; RSI = pointer to pixel data
    
    ; Calculate total bytes: pixelCount * 3 (each pixel is 3 bytes: B, G, R)
    mov rbx, rdx           ; RBX = pixel count
    imul rbx, 3            ; RBX = total bytes (loop limit)
    
    xor rdi, rdi           ; RDI = 0 (current index)

    ; === Main Processing Loop ===
ProcessLoop:
    cmp rdi, rbx           ; Check if we've processed all bytes
    jge Done               ; Exit if index >= total bytes
    
    ; --- Load Pixel Components ---
    ; BMP stores pixels in BGR order (Blue, Green, Red)
    movzx r12, byte ptr [rsi + rdi]       ; R12 = Blue  (0-255)
    movzx r13, byte ptr [rsi + rdi + 1]   ; R13 = Green (0-255)
    movzx r14, byte ptr [rsi + rdi + 2]   ; R14 = Red   (0-255)

    ; --- Apply Grayscale Formula ---
    ; Gray = (B*114 + G*587 + R*299) / 1000
    
    imul r12, 114          ; R12 = Blue * 114
    imul r13, 587          ; R13 = Green * 587
    imul r14, 299          ; R14 = Red * 299

    ; Accumulate the weighted sum
    mov r15, r12           ; R15 = Blue_term
    add r15, r13           ; R15 += Green_term
    add r15, r14           ; R15 = Total weighted sum
    
    ; --- Divide by 1000 to get final grayscale value ---
    mov rax, r15           ; RAX = weighted sum (dividend)
    xor rdx, rdx           ; RDX = 0 (clear upper bits for division)
    mov r8, 1000           ; R8 = 1000 (divisor)
    div r8                 ; RAX = sum / 1000, RDX = remainder
    
    ; RAX now contains the grayscale value (0-255)
    
    ; --- Store Grayscale Value ---
    ; Write the same gray value to all three channels
    mov byte ptr [rsi + rdi], al       ; Set Blue = Gray
    mov byte ptr [rsi + rdi + 1], al   ; Set Green = Gray
    mov byte ptr [rsi + rdi + 2], al   ; Set Red = Gray

    ; --- Advance to Next Pixel ---
    add rdi, 3             ; Move to next pixel (3 bytes forward)
    jmp ProcessLoop

Done:
    ; === Epilogue: Restore callee-saved registers ===
    pop r15
    pop r14
    pop r13
    pop r12
    pop rdi
    pop rsi
    pop rbx
    ret

AssemblyGrayscale endp

end
