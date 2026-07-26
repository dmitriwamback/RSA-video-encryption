# RSA encryption/decryption video app in C++
<p>The purpose of this test application is to demonstrate how RSA can be used to encrypt/decrypt .mp4 files in addition to using FFMPEG to load frames individually.</p>
<p> The program encrypts individual packets loaded from a video and then writes those encrypted packets to a .enc (encrypted) file. Afterwards, it decrypts that .enc file and converts them back into packets to encode a .mp4 video, retrieving both audio and video data.</p>
<p>The following demonstrates a brief explanation on how RSA encrypts and decrypts messages.</p>
<p>Prime numbers for this sample RSA program:</p>

$ p = 53 $

<p></p>

$ q = 61 $

<p>1. Compute <code>n</code>:</p>

$ n = pq = 53 * 61 = 3233 $

<p>2. Compute <code>φ(n)</code>:</p>

$$ φ(n) = (p-1)(q-1) = (53 - 1)(61 - 1) = 3120 $$

<p></p>

$ n $ acts as the modulus which becomes part of the private key. $ φ(n) $ is used to generate the key.

<p>3. Compute <code>e</code>:</p>

We need some exponent $ e $ such that $ 1 < e < φ(n) $ and $ gcd(e, φ(n)) = 1 $.

<p></p>

We will use $ e = 17 $ since $ gcd(17, 3120) = 1 $, meaning that  $ 3120\pmod{17} \neq 0 $ (equivalent to saying 3120 is not divisible by 17).

<p>4. Compute <code>d</code>:</p>

The variable $ d $ is the modular inverse of $ e\pmod{φ(n)} $ such that $ de \equiv 1\pmod{3120} $ or

<p></p>

$$ 17d = 3120x + 1 $$

<p></p>

Reversing the gcd process, $ d = 2753 $ and $ x = 15 $ which satisfy the equation above. Using the value for $ d$, we construct both the public key: <code>(e=17, n=3233)</code> which the server sends to the client and the private key <code>(d=2753, n=3233)</code> which the server keeps secret.

<p></p>

Alternatively, we could use a graphing calculator using the equation $ y = \frac{3120x + 1}{17} $ where we search for positive values for both $ x $ and $ y $ such that $ x \in \mathbb{N} $ and $ y \in \mathbb{N} $. In this scenario, $ y $ represents the value $ d $.

<p>5. Encryption:</p>

Suppose we take some number $ m = 60 $ and want to encrypt it. What we do is use the public key <code>(e=17, n=3233)</code> to compute $ c = m^e\pmod{n} = 60^{17}\pmod{3233} = 2790 $. The client sends this value to the server which will be decrypted to retrieve the original value.