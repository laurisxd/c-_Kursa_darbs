#include "mainwindow.h"
#include "ui_mainwindow.h"
// includes create ticket header file, so these two files have connection
#include "createticket.h"
// Includes QComboBox class library.
#include <QComboBox>
#include <QSqlQuery>



MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    // Program makes this automatically.
    ui->setupUi(this);

    // List of the available drivers.
    qDebug() << QSqlDatabase::drivers();

    // https://doc.qt.io/qt-6/qsqldatabase.html#tables
    // Making a connection to already existing database.
    // code example ir from reference site. PostgreSQL database.
    QSqlDatabase db = QSqlDatabase::addDatabase("QPSQL");
    db.setHostName("localhost");
    db.setDatabaseName("QtTicketing");
    db.setUserName("postgres");
    db.setPassword("kastanis1");
    if (db.open())
    {
        qDebug() << "Connected";
    }


    connect(ui->Btn_Exit, &QPushButton::clicked, this, &MainWindow::onBtn_ExitClicked);
    connect(ui->Btn_Delete, &QPushButton::clicked, this, &MainWindow::onBtn_DeleteClicked);
    connect(ui->Btn_Create, &QPushButton::clicked, this, &MainWindow::onBtn_CreateClicked);

    //https://doc.qt.io/qt-6/qtablewidget.html
    //designs a tablewidget.
    ui->table_Data->setColumnCount(6);
    ui->table_Data->setRowCount(0);
    ui->table_Data->setHorizontalHeaderLabels({"Id", "Title", "Description", "Priority", "Status", "Urgency"});
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onBtn_CreateClicked()
{
    // modal approach was used, so when the form is opened, i cant do anything to mainwindow :)
    // so it waits to close this createticket dialog.
    // https://www.youtube.com/watch?v=jgMhzRXemC8&t=49s
    createticket createTicket;
    createTicket.setWindowTitle("Create a New ticket");
    createTicket.setModal(true);

    // https://doc.qt.io/qt-6/qdialog.html
    // Signals that createTicket dialog is accepted. Return info to table.
    if (createTicket.exec() == QDialog::Accepted) {
        //
        int row = ui->table_Data->rowCount();
        ui->table_Data->insertRow(row);

        // sets the table with no editing possible.
        // https://doc.qt.io/qt-6/qabstractitemview.html#EditTrigger-enum
        ui->table_Data->setEditTriggers(QAbstractItemView::NoEditTriggers);

        // https://doc.qt.io/qt-6/qtablewidget.html#setItem
        // Sets the item for each row, which are made in createticket.ui mode.
        // logic from this video - https://www.youtube.com/watch?v=EyP4TIRpMss
        ui->table_Data->setItem(row, 0, new QTableWidgetItem(QString::number(TicketId++)));
        ui->table_Data->setItem(row, 1, new QTableWidgetItem(createTicket.title()));
        ui->table_Data->setItem(row, 2, new QTableWidgetItem(createTicket.description()));
        ui->table_Data->setItem(row, 3, new QTableWidgetItem(createTicket.priority()));
        ui->table_Data->setItem(row, 4, new QTableWidgetItem("Not Ready"));
        ui->table_Data->setItem(row, 5, new QTableWidgetItem(createTicket.urgency()));

        // https://doc.qt.io/qt-6/qtablewidget.html#setCellWidget
        // creates statusCombo object to ComboBox widget.
        QComboBox *statusCombo = new QComboBox();
        // adding items to statusCombo widget.
        statusCombo->addItems({"Not Ready", "In Progress", "Wait", "Ready"});
        // assigning newly made ComboBox object to row 4 = Status.
        ui->table_Data->setCellWidget(row, 4, statusCombo);

        // saves the status variable in statusVal, so i could bind it in DB for status
        QString statusVal = statusCombo->currentText();

        // Calling default connection. Because this prepare was out of scope.
        QSqlDatabase db = QSqlDatabase::database();
        // making a template for SQL.
        // https://doc.qt.io/qt-6/qsqlquery.html#prepare
        QSqlQuery query(db);
        query.prepare("INSERT INTO tickets (id, title, description, priority, status, urgency) "
                      "VALUES (:id, :title, :description, :priority, :status, :urgency) "
                      "ON CONFLICT (id) DO UPDATE SET "
                      "title = EXCLUDED.title, "
                      "description = EXCLUDED.description, "
                      "priority = EXCLUDED.priority, "
                      "status = EXCLUDED.status, "
                      "urgency = EXCLUDED.urgency"
        );
        // binding values, which are made in ticket form.
        query.bindValue(":id", ui->table_Data->item(row, 0)->text());
        query.bindValue(":title", ui->table_Data->item(row, 1)->text());
        query.bindValue(":description", ui->table_Data->item(row, 2)->text());
        query.bindValue(":priority", ui->table_Data->item(row, 3)->text());
        query.bindValue(":status", statusVal);
        query.bindValue(":urgency", ui->table_Data->item(row, 5)->text());
        query.exec();


    }
}


void MainWindow::onBtn_DeleteClicked()
{
    // returns the row of the current item.
    int row = ui->table_Data->currentRow();
    // if row is more than/or 0, removes row.
    if (row >= 0)
        ui->table_Data->removeRow(row);

}

// button to close the window.
void MainWindow::onBtn_ExitClicked()
{
    close();
}




