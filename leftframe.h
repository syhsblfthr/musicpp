#ifndef LEFTFRAME_H
#define LEFTFRAME_H

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>

class LeftFrame : public QWidget
{
    Q_OBJECT

    QVBoxLayout *layout, *sublayout;

    class SongName : public QLabel
    {
    public:
        explicit SongName(QWidget * = nullptr);
    } *songName;

    class ArtistName : public QLabel
    {
    public:
        explicit ArtistName(QWidget * = nullptr);
    } *artistName;

public:
    explicit LeftFrame(QWidget *parent = nullptr);
    ~LeftFrame();

private:
    QLabel *getSongName();

signals:
};

#endif // LEFTFRAME_H
