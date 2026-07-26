# RSA encryption/decryption video app in C++
<p>The purpose of this test application is to demonstrate how RSA can be used to encrypt/decrypt .mp4 files in addition to using FFMPEG to load frames individually.</p>
<p> The program encrypts individual packets loaded from a video and then writes those encrypted packets to a .enc (encrypted) file. Afterwards, it decrypts that .enc file and converts them back into packets to encode a .mp4 video, retrieving both audio and video data.</p>
<p>The following demonstrates a brief explanation on how RSA encrypts and decrypts messages.</p>
<p>Prime numbers for this sample RSA program:</p>

<code>p = 53</code>

<p></p>

<code>q = 61</code>

<p>1. Compute <code>n</code>:</p>

$$ n = pq = 53 * 61 = 3233 $$

<p>2. Compute <code>φ(n)</code>:</p>

$$ φ(n) = (p-1)(q-1) = (53 - 1)(61 - 1) = 3120 $$

<p></p>

<code>n</code>acts as the modulus which becomes part of the private key.<code>φ(n)</code>is used to generate the key.

<p>3. Compute <code>e</code>:</p>

We need some exponent<code>e</code>such that<code>1 < e < φ(n)</code>and<code>gcd(e, φ(n)) = 1</code>.

<p></p>

We will use<code>e = 17</code>since<code>gcd(17, 3120) = 1</code>, meaning that <code>3120 % 17 
!= 0</code>(equivalent to saying 3120 is not divisible by 17).

<p>4. Compute <code>d</code>:</p>

The variable<code>d</code>is the modular inverse of<code>e % φ(n)</code>such that<code>de ≅ 1 % 3120</code>or

<p></p>

$$ 17d = 3120x + 1 $$

<p></p>

Reversing the gcd process,<code>d = 2753</code>and<code>x = 15</code>which satisfy the equation above. Using the value for<code>d</code>, we construct both the public key: <code>(e=17, n=3233)</code> which the server sends to the client and the private key <code>(d=2753, n=3233)</code> which the server keeps secret.

<p></p>

Alternatively, we could use a graphing calculator using the equation<code>y = (3120x + 1)/17</code>where we search for positive values for both<code>x</code>and<code>y</code>such that<code>x ∈ N</code>and<code>y ∈ N</code>. In this scenario,<code>y</code>represents the value<code>d</code>.

<p>5. Encryption:</p>

Suppose we take some number<code>m = 60</code>and want to encrypt it. What we do is use the public key <code>(e=17, n=3233)</code> to compute<code>c = m^e % n = 60^17 % 3233 = 2790</code>. The client sends this value to the server which will be decrypted to retrieve the original value.