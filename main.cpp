// main.cpp
#include <QApplication>
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMediaMetaData>
#include <QFileInfo>
#include <QSlider>
#include <QFrame>
#include <QStyle>
#include <QPixmap>
#include <QInputDialog>
#include <QDir>
#include <QProcess>
#include <QMessageBox>
#include <QDirIterator>
#include <QListWidget>
#include <QStandardPaths>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QUrl>

class MainWindow : public QWidget {
public:
    QPixmap coverPixmap;
    QLabel *coverLabel;

    MainWindow(QWidget *parent = nullptr) : QWidget(parent) {}

protected:
    void resizeEvent(QResizeEvent *event) override {
        QWidget::resizeEvent(event);

        if (coverLabel && !coverPixmap.isNull()) {
            coverLabel->setPixmap(
                coverPixmap.scaled(
                    coverLabel->size(),
                    Qt::KeepAspectRatioByExpanding,
                    Qt::SmoothTransformation
                    )
                );
        }
    }
};

QPixmap loadThumbnail(const QString &audioPath)
{
    QFileInfo info(audioPath);

    QString base = info.absolutePath() + "/" + info.completeBaseName();

    QString jpg = base + ".jpg";
    QString png = base + ".png";

    if (QFile::exists(jpg))
        return QPixmap(jpg);

    if (QFile::exists(png))
        return QPixmap(png);

    return QPixmap();
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    MainWindow window;
    window.setWindowTitle("Music Player");
    window.resize(1050, 630);

    window.setStyleSheet(R"(
        QWidget {
            background-color: #181818;
            color: white;
            font-family: "Segoe UI";
        }

        QLabel#title {
            font-size: 26px;
            font-weight: 700;
        }

        QLabel#artist {
            font-size: 18px;
            color: #d0d0d0;
        }

        QFrame#queueBox {
            background-color: #242424;
            border-radius: 8px;
        }

        QFrame#queueInner {
            background-color: #6f6f6f;
            border-radius: 4px;
        }

        QPushButton {
            background-color: white;
            border-radius: 25px;
            color: black;
        }

        QPushButton#smallBtn {
            min-width: 36px;
            max-width: 36px;
            min-height: 36px;
            max-height: 36px;
        }

        QPushButton#playBtn {
            min-width: 54px;
            max-width: 54px;
            min-height: 54px;
            max-height: 54px;
        }

        QSlider::groove:horizontal {
            border: none;
            height: 6px;
            background: #d0d0d0;
            border-radius: 3px;
        }

        QSlider::handle:horizontal {
            background: white;
            width: 14px;
            margin: -4px 0;
            border-radius: 7px;
        }
    )");

    auto *mainLayout = new QVBoxLayout(&window);
    mainLayout->setContentsMargins(45, 30, 45, 35);
    mainLayout->setSpacing(25);

    // Top section
    auto *topLayout = new QHBoxLayout;
    topLayout->setSpacing(70);

    // Left side
    auto *leftLayout = new QVBoxLayout;
    leftLayout->setSpacing(12);

    QLabel *cover = new QLabel;
    QPixmap pixmap(":/cover.png");

    window.coverLabel = cover;
    window.coverPixmap = pixmap;

    // Replace with your own image path if needed
    pixmap.load("cover.png");

    cover->setPixmap(
        pixmap.scaled(
            380,
            380,
            Qt::KeepAspectRatioByExpanding,
            Qt::SmoothTransformation
            )
        );

    cover->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    cover->setMinimumSize(250, 250);
    cover->setStyleSheet("border-radius: 190px;");
    cover->setScaledContents(false);
    cover->setPixmap(
        pixmap.scaled(
            cover->size(),
            Qt::KeepAspectRatioByExpanding,
            Qt::SmoothTransformation
            )
        );

    QLabel *title = new QLabel("Feline Cat Kucing Neko");
    title->setObjectName("title");

    QLabel *artist = new QLabel("Shiro Shiregar ☆");
    artist->setObjectName("artist");

    leftLayout->addWidget(cover, 0, Qt::AlignLeft);
    leftLayout->addWidget(title);
    leftLayout->addWidget(artist);
    leftLayout->addStretch();

    // Right side
    auto *queueLayout = new QVBoxLayout;
    queueLayout->setSpacing(15);

    QLabel *queueTitle = new QLabel("Queue");
    queueTitle->setStyleSheet("font-size: 18px; font-weight: 600;");

    QFrame *queueBox = new QFrame;
    queueBox->setObjectName("queueBox");
    queueBox->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    auto *queueBoxLayout = new QVBoxLayout(queueBox);
    queueBoxLayout->setContentsMargins(20, 20, 20, 20);

    // Audio list widget
    QListWidget *audioList = new QListWidget;

    audioList->setStyleSheet(R"(
        QListWidget {
            background-color: #6f6f6f;
            border: none;
            border-radius: 4px;
            padding: 8px;
            font-size: 15px;
            color: white;
        }

        QListWidget::item {
            padding: 10px;
            border-radius: 4px;
        }

        QListWidget::item:selected {
            background-color: #b0b0b0;
            color: black;
        }

        QListWidget::item:hover {
            background-color: #8a8a8a;
        }
    )");

    queueBoxLayout->addWidget(audioList);
    audioList->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    // Music directory
    QString musicPath =
        QStandardPaths::writableLocation(
            QStandardPaths::MusicLocation
            );

    // Supported extensions
    QStringList filters;
    filters << "*.mp3"
            << "*.wav"
            << "*.flac"
            << "*.ogg"
            << "*.m4a";

    // Recursive iterator
    QDirIterator it(
        musicPath,
        filters,
        QDir::Files,
        QDirIterator::Subdirectories
        );

    // Store full paths
    QStringList audioPaths;

    auto refreshPlaylist = [&]()
    {
        audioList->clear();
        audioPaths.clear();

        QString musicPath =
            QStandardPaths::writableLocation(QStandardPaths::MusicLocation);

        QStringList filters;
        filters << "*.mp3"
                << "*.wav"
                << "*.flac"
                << "*.ogg"
                << "*.m4a";

        QDirIterator it(
            musicPath,
            filters,
            QDir::Files,
            QDirIterator::Subdirectories
            );

        while (it.hasNext()) {
            QString filePath = it.next();

            QFileInfo info(filePath);

            audioList->addItem(info.completeBaseName());
            audioList->item(audioList->count() - 1)->setToolTip(filePath);

            audioPaths.append(filePath);
        }
    };

    refreshPlaylist();

    // Top row inside playlist section
    auto *queueHeaderLayout = new QHBoxLayout;

    QPushButton *promptBtn = new QPushButton("+");
    promptBtn->setFixedSize(36, 36);

    promptBtn->setStyleSheet(R"(
    QPushButton {
        background-color: white;
        color: black;
        border-radius: 18px;
        font-size: 20px;
        font-weight: bold;
    }

    QPushButton:hover {
        background-color: #dcdcdc;
    }
)");

    queueHeaderLayout->addWidget(queueTitle);
    queueHeaderLayout->addStretch();
    queueHeaderLayout->addWidget(promptBtn);

    queueLayout->addLayout(queueHeaderLayout);
    queueLayout->addWidget(queueBox);

    topLayout->addLayout(leftLayout, 1);
    topLayout->addLayout(queueLayout, 1);

    // Controls
    auto *controlsLayout = new QHBoxLayout;
    controlsLayout->setSpacing(18);
    controlsLayout->setAlignment(Qt::AlignCenter);

    QPushButton *prevBtn = new QPushButton;
    prevBtn->setObjectName("smallBtn");
    prevBtn->setIcon(
        window.style()->standardIcon(QStyle::SP_MediaSeekBackward)
        );

    QPushButton *playBtn = new QPushButton;
    playBtn->setObjectName("playBtn");
    playBtn->setIcon(
        window.style()->standardIcon(QStyle::SP_MediaPlay)
        );

    QPushButton *nextBtn = new QPushButton;
    nextBtn->setObjectName("smallBtn");
        nextBtn->setIcon(
            window.style()->standardIcon(QStyle::SP_MediaSeekForward)
    );

    controlsLayout->addWidget(prevBtn);
    controlsLayout->addWidget(playBtn);
    controlsLayout->addWidget(nextBtn);

    QObject::connect(
        promptBtn,
        &QPushButton::clicked,
        [&]()
        {
            bool ok;

            QString url = QInputDialog::getText(
                &window,
                "Download Audio",
                "YouTube URL:",
                QLineEdit::Normal,
                "",
                &ok
                );

            if (!ok || url.isEmpty())
                return;

            QString musicPath =
                QStandardPaths::writableLocation(
                    QStandardPaths::MusicLocation
                    );

            QProcess *process = new QProcess(&window);

            QString program = "yt-dlp";

            QStringList args;

            args << "-x"
                 << "--audio-format" << "mp3"
                 << "--embed-thumbnail"
                 << "--write-thumbnail"
                 << "--convert-thumbnails" << "jpg"
                 << "-o" << (musicPath + "/%(title)s.%(ext)s")
                 << url;

            QObject::connect(
                process,
                QOverload<int, QProcess::ExitStatus>::of(
                    &QProcess::finished
                    ),
                [=, &window](int exitCode, QProcess::ExitStatus)
                {
                    if (exitCode == 0) {

                        refreshPlaylist();

                        QStringList filters;
                        filters << "*.mp3"
                                << "*.wav"
                                << "*.flac"
                                << "*.ogg"
                                << "*.m4a";

                        QDirIterator it(
                            musicPath,
                            filters,
                            QDir::Files,
                            QDirIterator::Subdirectories
                            );

                        while (it.hasNext()) {
                            QString filePath = it.next();

                            QFileInfo info(filePath);

                            QListWidgetItem *item =
                                new QListWidgetItem(
                                    info.completeBaseName()
                                    );

                            item->setToolTip(filePath);

                            audioList->addItem(item);
                        }

                        QMessageBox::information(
                            &window,
                            "Done",
                            "Download completed."
                            );
                    }
                    else {
                        QMessageBox::warning(
                            &window,
                            "Error",
                            "yt-dlp failed."
                            );
                    }

                    process->deleteLater();
                }
                );

            process->start(program, args);
        }
        );

    // Timeline
    auto *timelineLayout = new QVBoxLayout;
    timelineLayout->setSpacing(6);

    auto *timeLayout = new QHBoxLayout;

    QLabel *startTime = new QLabel("0:00");
    QLabel *endTime = new QLabel("0:00");

    startTime->setStyleSheet(
        "font-size: 16px; font-weight: 600;"
        );

    endTime->setStyleSheet(
        "font-size: 16px; font-weight: 600;"
        );

    timeLayout->addWidget(startTime);
    timeLayout->addStretch();
    timeLayout->addWidget(endTime);

    QSlider *slider =
        new QSlider(Qt::Horizontal);

    slider->setRange(0, 0);

    timelineLayout->addLayout(timeLayout);
    timelineLayout->addWidget(slider);

    // Media player
    QMediaPlayer *player = new QMediaPlayer;
    QAudioOutput *audioOutput = new QAudioOutput;
    audioOutput->setVolume(1.0);

    player->setAudioOutput(audioOutput);

    QString currentFile;
    int currentIndex = -1;

    // Selection handling
    QObject::connect(
        audioList,
        &QListWidget::itemClicked,
        [&](QListWidgetItem *item)
        {
            currentIndex = audioList->row(item);
            currentFile = item->toolTip();

            QPixmap thumb = loadThumbnail(currentFile);

            if (!thumb.isNull()) {
                cover->setPixmap(
                    thumb.scaled(
                        cover->size(),
                        Qt::KeepAspectRatioByExpanding,
                        Qt::SmoothTransformation
                        )
                    );
            }
            else {
                cover->setPixmap(QPixmap("default_cover.png"));
            }

            player->setSource(QUrl::fromLocalFile(currentFile));
            player->play();
        }
        );

    QObject::connect(
        nextBtn,
        &QPushButton::clicked,
        [&]() {
            if (audioPaths.isEmpty()) return;

            currentIndex++;
            if (currentIndex >= audioPaths.size())
                currentIndex = 0;

            currentFile = audioPaths[currentIndex];

            audioList->setCurrentRow(currentIndex);

            player->setSource(QUrl::fromLocalFile(currentFile));
            player->play();
        }
    );

    QObject::connect(
        prevBtn,
        &QPushButton::clicked,
        [&]() {
            if (audioPaths.isEmpty()) return;

            currentIndex--;
            if (currentIndex < 0)
                currentIndex = audioPaths.size() - 1;

            currentFile = audioPaths[currentIndex];

            audioList->setCurrentRow(currentIndex);

            player->setSource(QUrl::fromLocalFile(currentFile));
            player->play();
        }
    );

    // Play button
    QObject::connect(
        playBtn,
        &QPushButton::clicked,
        [&]()
        {
            // Resume if paused
            if (player->playbackState()
                == QMediaPlayer::PausedState)
            {
                player->play();

                playBtn->setIcon(
                    window.style()->standardIcon(
                        QStyle::SP_MediaPause
                        )
                    );

                return;
            }

            // Pause if already playing
            if (player->playbackState()
                == QMediaPlayer::PlayingState)
            {
                player->pause();

                playBtn->setIcon(
                    window.style()->standardIcon(
                        QStyle::SP_MediaPlay
                        )
                    );

                return;
            }

            // Start new track
            if (currentFile.isEmpty())
                return;

            player->setSource(
                QUrl::fromLocalFile(currentFile)
                );

            audioOutput->setVolume(1.0);

            player->play();

            playBtn->setIcon(
                window.style()->standardIcon(
                    QStyle::SP_MediaPause
                    )
                );
        }
        );

    QObject::connect(
        player,
        &QMediaPlayer::playbackStateChanged,
        [&](QMediaPlayer::PlaybackState state)
        {
            if (state == QMediaPlayer::PlayingState) {
                playBtn->setIcon(
                    window.style()->standardIcon(
                        QStyle::SP_MediaPause
                        )
                    );
            }
            else {
                playBtn->setIcon(
                    window.style()->standardIcon(
                        QStyle::SP_MediaPlay
                        )
                    );
            }
        }
        );

    // Synchronize UI with current media metadata
    QObject::connect(
        player,
        &QMediaPlayer::mediaStatusChanged,
        [&](QMediaPlayer::MediaStatus status)
        {
            if (status != QMediaPlayer::LoadedMedia)
                return;

            QString songTitle =
                player->metaData().stringValue(
                    QMediaMetaData::Title
                    );

            QString artistName =
                player->metaData().stringValue(
                    QMediaMetaData::ContributingArtist
                    );

            // Fallback if metadata missing
            if (songTitle.isEmpty()) {
                QFileInfo info(currentFile);
                songTitle = info.completeBaseName();
            }

            if (artistName.isEmpty()) {
                artistName = "Unknown Artist";
            }

            title->setText(songTitle);
            artist->setText(artistName);
        }
        );

    auto formatTime = [](qint64 ms)
    {
        int totalSeconds = ms / 1000;

        int minutes = totalSeconds / 60;
        int seconds = totalSeconds % 60;

        return QString("%1:%2")
            .arg(minutes)
            .arg(seconds, 2, 10, QChar('0'));
    };

    // Duration changed (new song loaded)
    QObject::connect(
        player,
        &QMediaPlayer::durationChanged,
        [&](qint64 duration)
        {
            slider->setRange(0, duration);

            endTime->setText(
                formatTime(duration)
                );
        }
        );

    // Playback position changed
    QObject::connect(
        player,
        &QMediaPlayer::positionChanged,
        [&](qint64 position)
        {
            // avoid fighting user dragging
            if (!slider->isSliderDown()) {
                slider->setValue(position);
            }

            startTime->setText(
                formatTime(position)
                );
        }
        );

    // Seeking via slider
    QObject::connect(
        slider,
        &QSlider::sliderMoved,
        [&](int position)
        {
            player->setPosition(position);
        }
        );

    QSlider *volumeSlider = new QSlider(Qt::Horizontal);
    volumeSlider->setRange(0, 100);
    volumeSlider->setValue(100);
    volumeSlider->setFixedWidth(120);

    QObject::connect(
        volumeSlider,
        &QSlider::valueChanged,
        [&](int value) {
            audioOutput->setVolume(value / 100.0);
        }
    );

    controlsLayout->addWidget(volumeSlider);

    // Assemble
    mainLayout->addLayout(topLayout);
    mainLayout->addLayout(controlsLayout);
    mainLayout->addLayout(timelineLayout);
    // mainLayout->addStretch();

    window.show();

    return app.exec();
}