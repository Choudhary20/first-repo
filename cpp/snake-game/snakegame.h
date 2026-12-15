#ifndef SNAKEGAME_H
#define SNAKEGAME_H

#include <QWidget>
#include <QList>
#include <QPoint>
#include <QTimer>
#include <QLabel>

class SnakeGame : public QWidget
{
    Q_OBJECT

public:
    explicit SnakeGame(QWidget *parent = nullptr);
    void resetGame();

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private slots:
    void gameLoop();

private:
    void placeFood();
    void updateScore();

    QList<QPoint> snake;
    QPoint food;
    int direction;
    int newDirection;
    int score;
    bool gameOver;
    bool paused;
    QTimer *timer;
    QLabel *scoreLabel;
};

#endif // SNAKEGAME_H