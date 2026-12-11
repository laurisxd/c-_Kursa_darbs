#ifndef CREATETICKET_H
#define CREATETICKET_H

#include <QDialog>
#include <QString>


namespace Ui {
class createticket;
}

class createticket : public QDialog
{
    Q_OBJECT

public:
    explicit createticket(QWidget *parent = nullptr);
    ~createticket();
    // Getter function, makes values readable, to mainWindow.
    QString title() const;
    QString description() const;
    QString priority() const;
    QString urgency() const;

private slots:
    void onTxBtn_CancelClicked();

    void onTxBtn_SaveClicked();

private:
    Ui::createticket *ui;
};

#endif // CREATETICKET_H
