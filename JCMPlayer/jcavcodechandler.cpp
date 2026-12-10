#include "jcavcodechandler.h"
#include <QDebug>
#include <QSize>

JCAVCodecHandler::JCAVCodecHandler()
    :m_videoPathString(""),
    m_videoWidth(0),
    m_videoHeight(0),
    m_pVideoCodecCtx(nullptr),
    m_pAudioCodecCtx(nullptr)
{
    qDebug() <<"FFmpeg:"<<av_version_info();
}

JCAVCodecHandler::~JCAVCodecHandler()
{

}

void JCAVCodecHandler::SetVideoFilePath(const QString &path)
{
    m_videoPathString = path;
}

QString JCAVCodecHandler::GetVideoFilePath()
{
    return m_videoPathString;
}

QSize JCAVCodecHandler::GetMediaWidthHeight()
{
    return QSize(0,0);
}

int JCAVCodecHandler::InitVideoCodec()
{
    //首先判断视频文件是否存在
    if(m_videoPathString.isEmpty())
    {
        qDebug() <<" video file path is Empty....";
        return -1;
    }

    QByteArray pathBytesArray = m_videoPathString.toLocal8Bit();
    const char* filePath = pathBytesArray.data();

    //打开文件
    if(avformat_open_input(&m_pFormatCtx,filePath,nullptr,nullptr)!=0)
    {
        qDebug() << "Open input stream failed...";
        return -1;
    }

    //读取码流信息
    if(avformat_find_stream_info(m_pFormatCtx,nullptr)<0)
    {
        qDebug() << "avformat_find_stream_info failed...";
        avformat_close_input(&m_pFormatCtx);
        return -1;
    }

    av_dump_format(m_pFormatCtx,0,filePath,0);

    m_audioStreamIdx = -1;
    m_videoStreamIdx = -1;

    //检查打开的容器中每一路流
    for(int i = 0 ; i < (int)m_pFormatCtx->nb_streams; i++)
    {
        AVCodecParameters* codecParameters = m_pFormatCtx->streams[i]->codecpar;
        if(codecParameters->codec_type == AVMEDIA_TYPE_AUDIO)
        {
            AVStream* stream = m_pFormatCtx->streams[i];
            const AVCodec* codec = avcodec_find_decoder(stream->codecpar->codec_id);

            if(!codec)
            {
                qDebug() << "Audio codec is NULL"<<Qt::endl;
                return -1;
            }

            m_pAudioCodecCtx = avcodec_alloc_context3(codec);
            if(!m_pAudioCodecCtx)
            {
                qDebug() << "m_pAudioCodecCtx codec is NULL"<<Qt::endl;
                return -1;
            }

            if(avcodec_parameters_to_context(m_pAudioCodecCtx,stream->codecpar) < 0)
            {
                avcodec_free_context(&m_pAudioCodecCtx);
                return -1;
            }

            if(avcodec_open2(m_pAudioCodecCtx,codec,nullptr) < 0)
            {
                avcodec_free_context(&m_pAudioCodecCtx);
                qDebug() << "Couldn't open audio codec";
                return -1;
            }
        }
        else if(codecParameters->codec_type == AVMEDIA_TYPE_VIDEO)
        {
            AVStream* stream = m_pFormatCtx->streams[i];
            const AVCodec* codec = avcodec_find_decoder(stream->codecpar->codec_id);

            if(!codec)
            {
                qDebug() << "Video codec is NULL"<<Qt::endl;
                return -1;
            }

            m_pVideoCodecCtx = avcodec_alloc_context3(codec);
            if(!m_pVideoCodecCtx)
            {
                qDebug() << "m_pVideoCodecCtx codec is NULL"<<Qt::endl;
                return -1;
            }
            if(avcodec_parameters_to_context(m_pVideoCodecCtx,stream->codecpar) < 0)
            {
                avcodec_free_context(&m_pVideoCodecCtx);
                return -1;
            }

            if(avcodec_open2(m_pVideoCodecCtx,codec,nullptr) < 0)
            {
                avcodec_free_context(&m_pVideoCodecCtx);
                qDebug() << "Couldn't open audio codec";
                return -1;
            }
        }
    }

    m_videoWidth = m_pVideoCodecCtx->width;
    m_videoHeight = m_pVideoCodecCtx->height;

    AVStream* videoStream = m_pFormatCtx->streams[m_videoStreamIdx];
    AVStream* audioStream = m_pFormatCtx->streams[m_audioStreamIdx];

    m_vStreamRational = videoStream->time_base;
    m_aStreamRational = audioStream->time_base;

    qDebug() << "Video size: " << m_videoWidth << "x" << m_videoHeight;
    qDebug() << "Video time base: " << m_vStreamRational.num << "/" << m_vStreamRational.den;
    qDebug() << "Audio time base: " << m_aStreamRational.num << "/" << m_aStreamRational.den;

    return 0;
}

void JCAVCodecHandler::UnInitVideoCodec()
{
    return;
}

