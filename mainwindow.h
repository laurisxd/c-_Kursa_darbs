#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include <QSqlDatabase>
#include <QDebug>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onBtn_CreateClicked();

    void onBtn_DeleteClicked();

    void onBtn_ExitClicked();

private:
    Ui::MainWindow *ui;
    int TicketId = 1;
};
#endif // MAINWINDOW_H
