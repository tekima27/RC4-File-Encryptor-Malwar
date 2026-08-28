#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// RC4 Key Scheduling Algorithm (KSA) - Identical to Encryptor
void rc4_init(unsigned char *S, unsigned char *key, int key_len) {
    int i, j = 0;
    unsigned char temp;
    for (i = 0; i < 256; i++) {
        S[i] = i;
    }
    for (i = 0; i < 256; i++) {
        j = (j + S[i] + key[i % key_len]) % 256;
        temp = S[i];
        S[i] = S[j];
        S[j] = temp;
    }
}

// RC4 PRGA & Crypt - Identical to Encryptor (XOR logic reverses itself)
void rc4_crypt(unsigned char *S, unsigned char *data, int data_len) {
    int i = 0, j = 0, k;
    unsigned char temp;
    for (k = 0; k < data_len; k++) {
        i = (i + 1) % 256;
        j = (j + S[i]) % 256;
        
        temp = S[i];
        S[i] = S[j];
        S[j] = temp;
        
        data[k] ^= S[(S[i] + S[j]) % 256];
    }
}

int main() {
    // Define the matching decryption key
    unsigned char key[] = "MySecretRC4Key"; 
    int key_len = strlen((char *)key);
    unsigned char S[256];

    // 1. Open file.txt in binary read mode
    FILE *file = fopen("file.txt", "rb");
    if (file == NULL) {
        printf("[-] Error: Could not open file.txt for reading.\n");
        return 1;
    }

    // 2. Find file size and read contents into a memory buffer
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    unsigned char *buffer = malloc(file_size);
    if (buffer == NULL) {
        printf("[-] Memory allocation failed.\n");
        fclose(file);
        return 1;
    }

    fread(buffer, 1, file_size, file);
    fclose(file);

    // 3. Decrypt the buffer using RC4
    rc4_init(S, key, key_len);
    rc4_crypt(S, buffer, file_size);

    // 4. Write the decrypted bytes back to file.txt
    file = fopen("file.txt", "wb");
    if (file == NULL) {
        printf("[-] Error: Could not open file.txt for writing.\n");
        free(buffer);
        return 1;
    }

    fwrite(buffer, 1, file_size, file);
    fclose(file);
    free(buffer);

    printf("[+] Success! file.txt has been decrypted using RC4.\n");
    return 0;
}
