#include <iostream>
#include <vector>

#include "RSA_Video.h"

int main() {

    RSA_Init();

    // REPLACE WITH YOUR OWN VIDEO PATHS
    const char* videoPath = "/Users/dmitriwamback/CLionProjects/RSA_Video_Encryption/videos/test_video.mp4";
    const char* encryptionPath = "/Users/dmitriwamback/CLionProjects/RSA_Video_Encryption/videos/test.enc";
    const char* decryptionPath = "/Users/dmitriwamback/CLionProjects/RSA_Video_Encryption/videos/decrypted_preview.mp4";

    RSA_EncryptVideoPackets(videoPath, encryptionPath);
    RSA_DecryptVideoPackets(encryptionPath, decryptionPath);

    std::cout << "done" << std::endl;
}