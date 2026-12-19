#include "source/export/Mp4VideoEncoder.h"

#if ! JUCE_WINDOWS && ! JUCE_MAC
namespace y2k::video_export
{
struct Mp4VideoEncoder::Impl
{
    Mp4EncoderConfig config;
    juce::String error;
    bool open = false;
};
Mp4VideoEncoder::Mp4VideoEncoder() : impl_ (std::make_unique<Impl>()) {}
Mp4VideoEncoder::~Mp4VideoEncoder() = default;
bool Mp4VideoEncoder::open (const Mp4EncoderConfig& config) { impl_->config = config; impl_->error = "MP4 export is not available on this Linux build yet."; impl_->open = false; return false; }
bool Mp4VideoEncoder::writeVideoFrameNv12 (const uint8_t*, size_t, int64_t) { return false; }
bool Mp4VideoEncoder::writeAudioSamplesInt16 (const int16_t*, int, int64_t) { return false; }
bool Mp4VideoEncoder::finish() { return false; }
void Mp4VideoEncoder::abort() { impl_->open = false; }
bool Mp4VideoEncoder::isOpen() const noexcept { return impl_->open; }
bool Mp4VideoEncoder::usedHardwareEncoder() const noexcept { return false; }
juce::String Mp4VideoEncoder::getLastError() const { return impl_->error; }
juce::File Mp4VideoEncoder::getPartFile() const { return makeTempPartFileForMp4 (impl_->config.outputFile); }
ProbedMp4Info probeAndDecodeMp4File (const juce::File&, double) { ProbedMp4Info info; info.error = "MP4 probing is not available on this Linux build."; return info; }
} // namespace y2k::video_export
#endif
