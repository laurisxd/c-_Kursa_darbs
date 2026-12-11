#include "createticket.h"
#include "ui_createticket.h"

createticket::createticket(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::createticket)
{
    ui->setupUi(this);
    // https://doc.qt.io/qt-6/qdialog.html#accept
    connect(ui->txBtn_Save, &QPushButton::clicked, this, &QDialog::accept);
    connect(ui->txBtn_Cancel, &QPushButton::clicked, this, &createticket::onTxBtn_CancelClicked);
    // https://www.youtube.com/watch?v=EyP4TIRpMss
    // adds choices to priority combobox
    ui->Combo_Priority->addItem("Low");
    ui->Combo_Priority->addItem("Medium");
    ui->Combo_Priority->addItem("High");
    // adds choices to urgency combobox
    ui->Combo_Urgency->addItem("Same working day");
    ui->Combo_Urgency->addItem("3 working days");
    ui->Combo_Urgency->addItem("5 working days");
    ui->Combo_Urgency->addItem("This week");
    ui->Combo_Urgency->addItem("This month");

}

createticket::~createticket()
{
    delete ui;
}

// button to close window.
void createticket::onTxBtn_CancelClicked()
{
    // closes the dialog window and MainWindow knows not to add a row.
    reject();
}

// button to save a ticket form.
void createticket::onTxBtn_SaveClicked()
{
    accept();
}

QString createticket::title() const {
    return ui->Edit_Title->text();
}
QString createticket::description() const {
    return ui->Edit_Description->text();
}
QString createticket::priority() const {
    return ui->Combo_Priority->currentText();
}
QString createticket::urgency() const {
    return ui->Combo_Urgency->currentText();
}


