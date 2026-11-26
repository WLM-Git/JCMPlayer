#ifndef JCMAINWINDOW_H
#define JCMAINWINDOW_H

#include <QMainWindow>
#include "jcaccodechandler.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class JCMainWindow;
}
QT_END_NAMESPACE

class JCMainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit JCMainWindow(QWidget *parent = nullptr);
    ~JCMainWindow() override;

    void dragEnterEvent(QDragEnterEvent* event) override;
    void dropEvent(QDropEvent* event) override;

private:
    void setupPlayerCentralWidget();
    void releasePlayerCentralWidget();
    void openMediaPlayerWithPath(const QString &filePath);

private:
    Ui::JCMainWindow *ui;
    JCACCodecHandler* m_pAVCodecHandler = nullptr;
};
#endif // JCMAINWINDOW_H
