# RC4 File Encryptor and Decryptor

## Objective

This project implements an educational RC4 stream cipher file encryption and decryption program in C.

The encryptor reads `file.txt` in binary mode, encrypts its contents using RC4 and a specified key, and writes the encrypted data back to the file.

The decryptor uses the same RC4 key to restore the original contents.

## Files

- `Encrypt.c` - RC4 encryption source code
- `Decrypt.c` - RC4 decryption source code
- `Encrypt` - Compiled encryptor
- `Decrypt` - Compiled decryptor
- `file.txt` - File used for the encryption/decryption demonstration

## Compilation

```bash
gcc Encrypt.c -o Encrypt
gcc Decrypt.c -o Decrypt
