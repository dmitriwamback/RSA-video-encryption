extern "C" {
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
}
#include <fstream>
#include <vector>
#include <cstring>
#include <iostream>

#define p 61
#define q 53
#define n (p * q)
#define phi ((p - 1) * (q - 1))
#define e 17

int d = 0;

inline void RSA_Init() {
    int x = 1;
    while (true) {
        if ((phi * x + 1) % e == 0) {
            d = (phi * x + 1) / e;
            break;
        }
        x++;
    }
    std::cout << "d = " << d << std::endl;
}

inline long long modpow(long long base, long long exp, long long mod) {
    long long result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) result = (result * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return result;
}

static const char MAGIC[4] = { 'R', 'V', 'E', 'C' };

struct StreamHeader {
    int codecType;   // AVMediaType
    int codecId;      // AVCodecID
    int format;       // pix_fmt or sample_fmt
    int width, height;
    int sampleRate, channels;
    int64_t bitRate;
    AVRational timeBase;
    int extradataSize; // extradata bytes follow immediately after in the file
};

inline bool RSA_EncryptVideoPackets(const char* inPath, const char* outPath) {
    AVFormatContext* inCtx = nullptr;
    if (avformat_open_input(&inCtx, inPath, nullptr, nullptr) != 0) {
        std::cerr << "Failed to open input: " << inPath << "\n";
        return false;
    }
    avformat_find_stream_info(inCtx, nullptr);

    std::ofstream out(outPath, std::ios::binary);
    if (!out) return false;

    out.write(MAGIC, 4);
    int numStreams = inCtx->nb_streams;
    out.write(reinterpret_cast<const char*>(&numStreams), sizeof(numStreams));

    for (int i = 0; i < numStreams; i++) {
        AVCodecParameters* cp = inCtx->streams[i]->codecpar;
        StreamHeader sh{};
        sh.codecType   = cp->codec_type;
        sh.codecId     = cp->codec_id;
        sh.format      = cp->format;
        sh.width       = cp->width;
        sh.height      = cp->height;
        sh.sampleRate  = cp->sample_rate;
        sh.channels    = cp->ch_layout.nb_channels;
        sh.bitRate     = cp->bit_rate;
        sh.timeBase    = inCtx->streams[i]->time_base;
        sh.extradataSize = cp->extradata_size;

        out.write(reinterpret_cast<const char*>(&sh), sizeof(sh));
        if (cp->extradata_size > 0)
            out.write(reinterpret_cast<const char*>(cp->extradata), cp->extradata_size);
    }

    AVPacket* pkt = av_packet_alloc();
    int packetCount = 0;

    while (av_read_frame(inCtx, pkt) >= 0) {
        std::vector<uint8_t> encrypted(pkt->size * 2);
        for (int i = 0; i < pkt->size; i++) {
            uint16_t c = static_cast<uint16_t>(modpow(pkt->data[i], e, n));
            std::memcpy(&encrypted[i * 2], &c, 2);
        }

        int streamIndex = pkt->stream_index;
        int64_t pts = pkt->pts, dts = pkt->dts, duration = pkt->duration;
        int flags = pkt->flags;
        int plainSize = pkt->size;
        int cipherSize = (int)encrypted.size();

        out.write(reinterpret_cast<const char*>(&streamIndex), sizeof(streamIndex));
        out.write(reinterpret_cast<const char*>(&pts), sizeof(pts));
        out.write(reinterpret_cast<const char*>(&dts), sizeof(dts));
        out.write(reinterpret_cast<const char*>(&duration), sizeof(duration));
        out.write(reinterpret_cast<const char*>(&flags), sizeof(flags));
        out.write(reinterpret_cast<const char*>(&plainSize), sizeof(plainSize));
        out.write(reinterpret_cast<const char*>(&cipherSize), sizeof(cipherSize));
        out.write(reinterpret_cast<const char*>(encrypted.data()), cipherSize);

        av_packet_unref(pkt);
        packetCount++;
    }

    av_packet_free(&pkt);
    avformat_close_input(&inCtx);
    out.close();

    std::cout << "Encrypted " << packetCount << " packets -> " << outPath << std::endl;
    return true;
}

inline bool RSA_DecryptVideoPackets(const char* inPath, const char* outPath) {
    std::ifstream in(inPath, std::ios::binary);
    if (!in) {
        std::cerr << "Could not open encrypted input: " << inPath << "\n";
        return false;
    }

    char magic[4];
    in.read(magic, 4);
    if (std::memcmp(magic, MAGIC, 4) != 0) {
        std::cerr << "Not a valid encrypted container\n";
        return false;
    }

    int numStreams;
    in.read(reinterpret_cast<char*>(&numStreams), sizeof(numStreams));

    AVFormatContext* outCtx = nullptr;
    avformat_alloc_output_context2(&outCtx, nullptr, nullptr, outPath);
    if (!outCtx) return false;

    std::vector<AVStream*> streams(numStreams);
    for (int i = 0; i < numStreams; i++) {
        StreamHeader sh;
        in.read(reinterpret_cast<char*>(&sh), sizeof(sh));

        AVStream* st = avformat_new_stream(outCtx, nullptr);
        st->codecpar->codec_type = (AVMediaType)sh.codecType;
        st->codecpar->codec_id   = (AVCodecID)sh.codecId;
        st->codecpar->format     = sh.format;
        st->codecpar->width      = sh.width;
        st->codecpar->height     = sh.height;
        st->codecpar->sample_rate = sh.sampleRate;
        av_channel_layout_default(&st->codecpar->ch_layout, sh.channels);
        st->codecpar->bit_rate   = sh.bitRate;
        st->time_base            = sh.timeBase;

        if (sh.extradataSize > 0) {
            st->codecpar->extradata = (uint8_t*)av_mallocz(sh.extradataSize + AV_INPUT_BUFFER_PADDING_SIZE);
            in.read(reinterpret_cast<char*>(st->codecpar->extradata), sh.extradataSize);
            st->codecpar->extradata_size = sh.extradataSize;
        }
        streams[i] = st;
    }

    if (!(outCtx->oformat->flags & AVFMT_NOFILE))
        avio_open(&outCtx->pb, outPath, AVIO_FLAG_WRITE);
    avformat_write_header(outCtx, nullptr);

    int packetCount = 0;
    while (true) {
        int streamIndex;
        int64_t pts, dts, duration;
        int flags, plainSize, cipherSize;

        if (!in.read(reinterpret_cast<char*>(&streamIndex), sizeof(streamIndex))) break;
        in.read(reinterpret_cast<char*>(&pts), sizeof(pts));
        in.read(reinterpret_cast<char*>(&dts), sizeof(dts));
        in.read(reinterpret_cast<char*>(&duration), sizeof(duration));
        in.read(reinterpret_cast<char*>(&flags), sizeof(flags));
        in.read(reinterpret_cast<char*>(&plainSize), sizeof(plainSize));
        in.read(reinterpret_cast<char*>(&cipherSize), sizeof(cipherSize));

        std::vector<uint8_t> cipherBuf(cipherSize);
        in.read(reinterpret_cast<char*>(cipherBuf.data()), cipherSize);

        AVPacket* pkt = av_packet_alloc();
        av_new_packet(pkt, plainSize);
        for (int i = 0; i < plainSize; i++) {
            uint16_t c;
            std::memcpy(&c, &cipherBuf[i * 2], 2);
            pkt->data[i] = static_cast<uint8_t>(modpow(c, d, n));
        }

        pkt->pts = pts;
        pkt->dts = dts;
        pkt->duration = duration;
        pkt->flags = flags;
        pkt->stream_index = streamIndex;

        av_interleaved_write_frame(outCtx, pkt);
        av_packet_free(&pkt);
        packetCount++;
    }

    av_write_trailer(outCtx);
    if (!(outCtx->oformat->flags & AVFMT_NOFILE))
        avio_closep(&outCtx->pb);
    avformat_free_context(outCtx);

    std::cout << "Decrypted " << packetCount << " packets -> " << outPath << std::endl;
    return true;
}