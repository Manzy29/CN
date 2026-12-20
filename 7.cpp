#include <iostream>
#include <numeric> 
#include <cmath>
using namespace std;

long long powerMod(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

int main() {
    cout << "----- RSA ENCRYPTION AND DECRYPTION -----\n";
  
    long long p, q;
    cout << "Enter first prime number (p): ";
    cin >> p;
    cout << "Enter second prime number (q): ";
    cin >> q;

    long long n = p * q;
    long long phi = (p - 1) * (q - 1);

    long long e = 2;
    while (e < phi) {
        if (std::gcd(e, phi) == 1) {
            break;
        }
        e++;
    }

    long long d = 2;
    while (d < phi) {
        if ((d * e) % phi == 1) {
            break;
        }
        d++;
    }

    cout << "Public Key  (e, n): (" << e << ", " << n << ")\n";
    cout << "Private Key (d, n): (" << d << ", " << n << ")\n";

    long long message;
    cout << "Enter message as a number: ";
    cin >> message;

    long long cipher = powerMod(message, e, n);
    long long decrypted = powerMod(cipher, d, n);

    cout << "Original message: " << message << "\n";
    cout << "Encrypted message: " << cipher << "\n";
    cout << "Decrypted message: " << decrypted << "\n";

    return 0;
}
