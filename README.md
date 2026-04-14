# Module 4 Midterm

This program demonstrates a simple substitution cipher encryption, SHA-256 hashing, and digital signatures. The program input is first encrypted and decrypted using a simple Caesar cipher, then an SHA-256 hash is generated for the input. An RSA signature is then created using the hash, which is then verified to ensure the hashed data is still the same.

This solution upholds confidentiality because it ensures that the only people who can access the encrypted message are those with the key. It upholds integrity, too, because it verifies the signature of the hash to ensure it is unaltered. Lastly, it upholds availability because the message can be accessed at any time.

In this program, entropy is important to ensure the RSA keys are secure. If they RSA keys were not random, they could end up compromised through brute-force. Entropy makes it much more difficult to guess the keys.
