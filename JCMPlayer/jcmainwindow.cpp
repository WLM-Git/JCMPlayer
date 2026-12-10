#include "jcmainwindow.h"
#include "ui_jcmainwindow.h"
#include <QDropEvent>
#include <QMimeData>

JCMainWindow::JCMainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::JCMainWindow)
{
    ui->setupUi(this);

    setAcceptDrops(true);
}

JCMainWindow::~JCMainWindow()
{
    releasePlayerCentralWidget();
    delete ui;
}

void JCMainWindow::dragEnterEvent(QDragEnterEvent *event)
{
    if(event->mimeData()->hasUrls())
    {
        event->acceptProposedAction();
    }
    else
    {
        event->ignore();
    }
}

void JCMainWindow::dropEvent(QDropEvent *event)
{
    //根据拖动进来的事件获取文件的信息。
    QUrl url = event->mimeData()->urls().first();
    if(url.isEmpty())
    {
        qDebug() <<  "URL is Empty!" << Qt::endl;
        return;
    }

    QString filePath = url.toLocalFile();

    openMediaPlayerWithPath(filePath);

}

void JCMainWindow::setupPlayerCentralWidget()
{
    m_pAVCodecHandler = new JCAVCodecHandler();
}

void JCMainWindow::releasePlayerCentralWidget()
{
    delete  m_pAVCodecHandler;
}

void JCMainWindow::openMediaPlayerWithPath(const QString &filePath)
{
    if(filePath.isEmpty())
    {
        qDebug() << "filePath is Empty";
        return;
    }
    releasePlayerCentralWidget();

    setupPlayerCentralWidget();

    if(m_pAVCodecHandler != nullptr)
    {
        m_pAVCodecHandler->SetVideoFilePath(filePath);
        m_pAVCodecHandler->InitVideoCodec();
    }

    QSize videoSize = m_pAVCodecHandler->GetMediaWidthHeight();
    qDebug() << "filePath:" << m_pAVCodecHandler->GetVideoFilePath() << Qt::endl;
}