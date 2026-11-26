#include "jcaccodechandler.h"
#include <QDebug>
#include <QSize>

JCACCodecHandler::JCACCodecHandler()\
    :m_videoPathString(""),
    m_videoWidth(0),
    m_videoHeight(0)
{
    qDebug() <<"FFmpeg:"<<av_version_info();
}

JCACCodecHandler::~JCACCodecHandler()
{

}

void JCACCodecHandler::SetVideoFilePath(const QString &path)
{
    m_videoPathString = path;
}

QString JCACCodecHandler::GetVideoFilePath()
{
    return m_videoPathString;
}

QSize JCACCodecHandler::GetMediaWidthHeight()
{
    return QSize(0,0);
}

int JCACCodecHandler::InitVideoCodec()
{
    //首先判断视频文件是否存在
    if(m_videoPathString.isEmpty())
    {
        qDebug() <<" video file path is Empty....";
        return -1;
    }

    QByteArray pathBytesArray = m_videoPathString.toLocal8Bit();
    const char* filePath = pathBytesArray.data();

    if(avformat_open_input(&m_pFormatCtx,filePath,nullptr,nullptr)!=0)
    {
        qDebug() << "Open input stream failed...";
        return -1;
    }

    if(avformat_find_stream_info(m_pFormatCtx,nullptr)<0)
    {
        qDebug() << "avformat_find_stream_infofailed...";
        return -1;
    }

    av_dump_format(m_pFormatCtx,0,filePath,0);

    return 0;
}

void JCACCodecHandler::UnInitVideoCodec()
{
    return;
}

