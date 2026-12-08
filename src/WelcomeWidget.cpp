#include "WelcomeWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QListWidget>
#include <QFileInfo>
#include <QIcon>
#include <QPixmap>
#include <QCoreApplication>
#include <QTextBrowser>
#include <QScrollBar>

WelcomeWidget::WelcomeWidget(QWidget *parent) : QWidget(parent)
{
    setStyleSheet("background-color: #1e1e1e;");

    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(40, 40, 40, 40);
    mainLayout->setSpacing(40);

    // --- ЛЕВАЯ КОЛОНКА ---
    QVBoxLayout *leftLayout = new QVBoxLayout();
    leftLayout->setSpacing(12);

    QLabel *logoLabel = new QLabel();
    QPixmap logo(":/hoftext.png");
    if (!logo.isNull()) {
        logoLabel->setPixmap(logo.scaled(100, 100, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
    logoLabel->setAlignment(Qt::AlignLeft);

    QLabel *titleLabel = new QLabel("<h1 style='color: #ffffff; font-size: 32px; margin-bottom: 0;'>Хоф.Текст</h1>");

    QLabel *subtitleLabel = new QLabel("<p style='color: #969696; font-size: 16px; margin-top: 5px; margin-bottom: 2px;'>Российский текстовый редактор</p>");

    QLabel *versionLabel = new QLabel(QString("<p style='color: #6e7681; font-size: 12px; margin-top: 0;'>Версия %1 | Linyphiidae</p>").arg(QCoreApplication::applicationVersion()));

    leftLayout->addWidget(logoLabel);
    leftLayout->addWidget(titleLabel);
    leftLayout->addWidget(subtitleLabel);
    leftLayout->addWidget(versionLabel);
    leftLayout->addSpacing(25);

    QString btnStyle = R"(
        QPushButton {
            background-color: #2a2d2e;
            color: #ffffff;
            border: 1px solid #3c3c3c;
            border-radius: 6px;
            padding: 12px 20px;
            font-size: 14px;
            text-align: left;
        }
        QPushButton:hover {
            background-color: #37373d;
            border: 1px solid #007acc;
        }
    )";

    QPushButton *createBtn = new QPushButton("Создать файл");
    createBtn->setStyleSheet(btnStyle);
    createBtn->setCursor(Qt::PointingHandCursor);
    connect(createBtn, &QPushButton::clicked, this, &WelcomeWidget::createRequested);

    QPushButton *openBtn = new QPushButton("Открыть файл...");
    openBtn->setStyleSheet(btnStyle);
    openBtn->setCursor(Qt::PointingHandCursor);
    connect(openBtn, &QPushButton::clicked, this, &WelcomeWidget::openRequested);

    QPushButton *clearBtn = new QPushButton("Очистить историю");
    clearBtn->setStyleSheet(btnStyle);
    clearBtn->setCursor(Qt::PointingHandCursor);
    connect(clearBtn, &QPushButton::clicked, this, &WelcomeWidget::clearHistoryRequested);

    leftLayout->addWidget(createBtn);
    leftLayout->addWidget(openBtn);
    leftLayout->addWidget(clearBtn);

    leftLayout->addSpacing(20);

    // --- БЛОК "ЧТО НОВОГО" ---
    QLabel *changelogTitle = new QLabel("<h3 style='color: #cccccc; margin-bottom: 5px;'>Что нового в 0.1.2</h3>");
    leftLayout->addWidget(changelogTitle);

    QTextBrowser *changelog = new QTextBrowser();
    changelog->setStyleSheet(R"(
        QTextBrowser {
            background-color: transparent;
            border: none;
            color: #969696;
            font-size: 13px;
        }
        QScrollBar:vertical { width: 8px; background: transparent; }
        QScrollBar::handle:vertical { background: #3c3c3c; border-radius: 4px; }
    )");
    changelog->setHtml(
        "<ul style='margin-left: -20px; padding-left: 0;'>"
        "<li><b>Ребрендинг.</b> Редактор полностью обновлён в соответствии с новым названием и логотипом.</li>"
        "<li><b>Экран приветствия.</b> Теперь, если у вас нет открытых файлов, отображается стартовое меню с кнопками быстрого доступа, списком недавних документов и сводкой изменений текущей версии.</li>"
        "<li><b>Обновлённая панель инструментов.</b> Добавлены новые элементы «Отменить» и «Повторить».</li>"
        "<li><b>Пункт «Справка».</b> Переработано окно «О программе» и добавлен новый элемент «Сообщить об ошибке», позволяющий быстро перейти в обсуждение.</li>"
        "</ul>"
    );
    leftLayout->addWidget(changelog);
    leftLayout->addStretch();

    mainLayout->addLayout(leftLayout);


    // --- ПРАВАЯ КОЛОНКА ---
    QVBoxLayout *rightLayout = new QVBoxLayout();

    QLabel *recentTitle = new QLabel("<h3 style='color: #cccccc;'>Последние файлы</h3>");
    rightLayout->addWidget(recentTitle);

    m_recentList = new QListWidget();
    m_recentList->setStyleSheet(R"(
        QListWidget {
            background-color: #252526;
            border: 1px solid #333333;
            border-radius: 6px;
            padding: 5px;
            outline: none;
        }
        QListWidget::item {
            padding: 10px;
            border-bottom: 1px solid #2a2d2e;
            color: #d4d4d4;
        }
        QListWidget::item:hover {
            background-color: #2a2d2e;
            color: #ffffff;
        }
        QListWidget::item:selected {
            background-color: #37373d;
            color: #ffffff;
        }
    )");

    rightLayout->addWidget(m_recentList);

    connect(m_recentList, &QListWidget::itemClicked, this, [this](QListWidgetItem *item) {
        if (item) emit recentFileClicked(item->data(Qt::UserRole).toString());
    });

        mainLayout->addLayout(rightLayout);

        mainLayout->setStretch(0, 1);
        mainLayout->setStretch(1, 2);
}

void WelcomeWidget::setRecentFiles(const QStringList &files)
{
    m_recentList->clear();
    if (files.isEmpty()) {
        QListWidgetItem *item = new QListWidgetItem("История пуста");
        item->setFlags(Qt::NoItemFlags);
        item->setForeground(QColor("#6e7681"));
        m_recentList->addItem(item);
        return;
    }

    for (const QString &path : files) {
        QFileInfo fi(path);
        QListWidgetItem *item = new QListWidgetItem(fi.fileName() + "\n" + fi.absolutePath());
        item->setData(Qt::UserRole, path);
        m_recentList->addItem(item);
    }
}
