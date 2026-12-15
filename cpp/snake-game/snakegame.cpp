#include "snakegame.h"
#include <QKeyEvent>
#include <QPainter>
#include <QRandomGenerator>
#include <QVBoxLayout>
#include <QFont>

SnakeGame::SnakeGame(QWidget *parent) : QWidget(parent)
{
    setFixedSize(400, 480);
    setStyleSheet("background-color: #111;");
    setWindowTitle("Qt Snake Game");

    scoreLabel = new QLabel(this);
    scoreLabel->setStyleSheet("QLabel { color: white; font: bold 18px; }");
    scoreLabel->setAlignment(Qt::AlignCenter);
    scoreLabel->setGeometry(0, 400, 400, 40);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &SnakeGame::gameLoop);

    resetGame();
    timer->start(150);
}

void SnakeGame::resetGame()
{
    snake.clear();
    snake << QPoint(10, 10) << QPoint(9, 10) << QPoint(8, 10) << QPoint(7, 10);
    direction = Qt::Key_Right;
    newDirection = direction;
    gameOver = false;
    paused = false;
    score = 0;
    placeFood();
    updateScore();
}

void SnakeGame::placeFood()
{
    while (true)
    {
        food = QPoint(
            QRandomGenerator::global()->bounded(20),
            QRandomGenerator::global()->bounded(20));
        if (!snake.contains(food))
            break;
    }
}

void SnakeGame::updateScore()
{
    scoreLabel->setText(QString("Score: %1").arg(score));
}

void SnakeGame::gameLoop()
{
    if (gameOver || paused)
        return;

    direction = newDirection;
    QPoint head = snake.first();

    switch (direction)
    {
    case Qt::Key_Up:
        head.ry()--;
        break;
    case Qt::Key_Down:
        head.ry()++;
        break;
    case Qt::Key_Left:
        head.rx()--;
        break;
    case Qt::Key_Right:
        head.rx()++;
        break;
    }

    if (head.x() < 0 || head.x() >= 20 ||
        head.y() < 0 || head.y() >= 20 ||
        snake.contains(head))
    {
        gameOver = true;
        repaint();
        return;
    }

    snake.prepend(head);

    if (head == food)
    {
        score += 10;
        placeFood();
        updateScore();
    }
    else
    {
        snake.removeLast();
    }

    repaint();
}

void SnakeGame::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_R)
    {
        resetGame();
        return;
    }

    if (event->key() == Qt::Key_P && !gameOver)
    {
        paused = !paused;
        return;
    }

    if ((event->key() == Qt::Key_Up && direction != Qt::Key_Down) ||
        (event->key() == Qt::Key_Down && direction != Qt::Key_Up) ||
        (event->key() == Qt::Key_Left && direction != Qt::Key_Right) ||
        (event->key() == Qt::Key_Right && direction != Qt::Key_Left))
    {
        newDirection = event->key();
    }
}

void SnakeGame::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setPen(Qt::darkGreen);
    painter.drawRect(19, 19, 362, 362);

    for (const QPoint &point : snake)
    {
        QRect rect(20 + point.x() * 18, 20 + point.y() * 18, 16, 16);
        painter.fillRect(rect, snake.first() == point ? Qt::green : QColor(0, 180, 0));
        painter.drawRect(rect);
    }

    QRect foodRect(20 + food.x() * 18, 20 + food.y() * 18, 16, 16);
    painter.setBrush(Qt::red);
    painter.drawEllipse(foodRect);

    if (gameOver)
    {
        painter.setPen(Qt::white);
        painter.setFont(QFont("Arial", 24, QFont::Bold));
        painter.drawText(rect(), Qt::AlignCenter, "Game Over!\nPress R to Restart");
    }
    else if (paused)
    {
        painter.setPen(Qt::white);
        painter.setFont(QFont("Arial", 24, QFont::Bold));
        painter.drawText(rect(), Qt::AlignCenter, "Paused\nPress P to Resume");
    }
}