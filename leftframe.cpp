#include "leftframe.h"

LeftFrame::LeftFrame(QWidget *parent)
    : QWidget(parent)
{
    layout = new QVBoxLayout;
    sublayout = new QVBoxLayout;
    songName = new SongName;
    artistName = new ArtistName;

    this->setLayout(layout);

    songName->setText("Feline Cat Kucing Neko!");
    artistName->setText("Shiro Shiregar");

    layout->addLayout(sublayout);
    layout->setAlignment(sublayout, Qt::AlignBottom);

    sublayout->addWidget(songName);
    sublayout->addWidget(artistName);
}

LeftFrame::~LeftFrame()
{
    delete sublayout;
    delete layout;
    delete songName;
    delete artistName;
}

LeftFrame::SongName::SongName(QWidget *parent)
    : QLabel("", parent)
{
    QFont font;

    font.setPointSize(32);
    font.setWeight(QFont::Bold);
    setFont(font);
}

LeftFrame::ArtistName::ArtistName(QWidget *parent)
    : QLabel("", parent)
{
    QFont font;

    font.setPointSize(24);
    setFont(font);
}
