#ifndef WELCOMEWIDGET_H
#define WELCOMEWIDGET_H

#include <QWidget>
#include <QStringList>

class QListWidget;
class QLabel;

class WelcomeWidget : public QWidget
{
    Q_OBJECT

public:
    explicit WelcomeWidget(QWidget *parent = nullptr);
    void setRecentFiles(const QStringList &files);

signals:
    void createRequested();
    void openRequested();
    void clearHistoryRequested();
    void recentFileClicked(const QString &filePath);

private:
    QListWidget *m_recentList;
};

#endif
