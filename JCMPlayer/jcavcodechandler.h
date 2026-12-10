#ifndef JCAVCODECHANDLER_H
#define JCAVCODECHANDLER_H

#include <QObject>
extern "C"
{
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libswscale/swscale.h>
#include <libswresample/swresample.h>
#include <libavutil/imgutils.h>
}


enum MediaPlayStatus
{
    MEDIAPLAT_STATUS_PLAYING = 0,
    MEDIAPLAY_STATUS_PAUSE,
    MEDIAPLAY_STATUS_SEEK,
    MEDIAPLAY_STATUS_STOP
};

class JCAVCodecHandler
{
public:
    explicit JCAVCodecHandler();
    virtual ~JCAVCodecHandler();

    void SetVideoFilePath(const QString& path);
    QString GetVideoFilePath();
    QSize GetMediaWidthHeight();

    int InitVideoCodec();
    void UnInitVideoCodec();

private:
    QString m_videoPathString;
    int     m_videoWidth;
    int     m_videoHeight;

    int     m_videoStreamIdx;
    int     m_audioStreamIdx;

    AVFormatContext*    m_pFormatCtx = nullptr;

    AVCodecContext*     m_pVideoCodecCtx  = nullptr;
    AVCodecContext*     m_pAudioCodecCtx  = nullptr;

    AVRational        m_vStreamRational;
    AVRational        m_aStreamRational;

};

#endif // JCAVCODECHANDLER_H
