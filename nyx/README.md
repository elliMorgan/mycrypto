# NYX

Nyx is a cryptographic algorithm based off of the [AES Encryption algorithm](https://csrc.nist.gov/pubs/fips/197/final).
A new idea introduced to this algorithm is the dependence of the encryption operations carried out on the plaintext.
This makes reversing the algorithm more difficult, by introducing a level of obscurity to the operations.

TODO:
* Introduce noise injection or ensure constant time complexities for each possible round to prevent timing attacks.
* Provide documentation.
