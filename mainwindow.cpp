#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFileDialog>
#include <QMessageBox>

#include <stdexcept>

#include "efd_calc.h"
#include "serialize_data.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // table header
    retranslateTableHeaders();
    ui->tableWidget->horizontalHeader()->resizeSections(QHeaderView::ResizeToContents);

    connect(ui->btnClear, &QPushButton::clicked, this, &MainWindow::clearTable);
    connect(ui->tableWidget, &QTableWidget::cellClicked, this, &MainWindow::addNewRow);
    connect(ui->btnCalculate, &QPushButton::clicked, this, &MainWindow::calculateEfd);
    connect(ui->actionSave_data, &QAction::triggered, this, &MainWindow::saveDataToFile);
    connect(ui->actionOpen_data, &QAction::triggered, this, &MainWindow::openDataFromFile);
    connect(ui->actionSave_efd, &QAction::triggered, this, &MainWindow::saveEfdToFile);
    connect(ui->actionAbout, &QAction::triggered, this, &MainWindow::showAboutDialog);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::retranslateTableHeaders()
{
    ui->tableWidget->setHorizontalHeaderLabels({tr("energy, keV"), "n1", "n2", "efd"});
}

void MainWindow::clearTable()
{
    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(1);
}

void MainWindow::addNewRow(int row, [[__maybe_unused__]]int column)
{
    if (row + 1 == ui->tableWidget->rowCount()) {
        ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    }
}

bool MainWindow::checkRow(int row) {
    if (!ui->tableWidget->item(row, 0) || !ui->tableWidget->item(row, 1) || !ui->tableWidget->item(row, 2)) {
        return false;
    }
    if (ui->tableWidget->item(row, 0)->text().isEmpty() && ui->tableWidget->item(row, 1)->text().isEmpty() && ui->tableWidget->item(row, 2)->text().isEmpty()) {
        return false;
    }
    if (ui->tableWidget->item(row, 0)->text().isEmpty() || ui->tableWidget->item(row, 1)->text().isEmpty() || ui->tableWidget->item(row, 2)->text().isEmpty()) {
        throw std::runtime_error(tr("Empty data in table at row").toStdString() + std::to_string(row));
    }
    return true;
}

double convertToDoubleWithThrow(const QString& str, const QString& error_message) {
    bool is_number = true;
    double value = str.toDouble(&is_number);
    if (!is_number) {
        throw std::runtime_error(error_message.toStdString() + str.toStdString());
    }
    if (value <= 0) {
        throw std::runtime_error(error_message.toStdString() + str.toStdString());
    }
    return value;
}

std::tuple<std::vector<double>, std::vector<double>, std::vector<double>> MainWindow::readTable() {
    std::vector<double> energies;
    std::vector<double> n1;
    std::vector<double> n2;
    for (int row = 0; row < ui->tableWidget->rowCount(); ++row) {
        // if empty row -> break
        // if not full row -> throw exception
        if (!checkRow(row)) {
            break;
        }

        QString error_message = tr("wrong data in table: ");
        energies.push_back(convertToDoubleWithThrow(ui->tableWidget->item(row, 0)->text(), error_message));
        n1.push_back(convertToDoubleWithThrow(ui->tableWidget->item(row, 1)->text(), error_message));
        n2.push_back(convertToDoubleWithThrow(ui->tableWidget->item(row, 2)->text(), error_message));
    }
    return std::make_tuple(energies, n1, n2);
}

std::vector<double> MainWindow::readEfdFromTable() {
    std::vector<double> efd;
    for (int row = 0; row < ui->tableWidget->rowCount(); ++row) {
        if (!ui->tableWidget->item(row, 3) || ui->tableWidget->item(row, 3)->text().isEmpty()) {
            break;
        }
        efd.push_back(convertToDoubleWithThrow(ui->tableWidget->item(row, 3)->text(), tr("wrong efd in table: ")));
    }
    return efd;
}

void MainWindow::clearEfdColumn() {
    for (int row = 0; row < ui->tableWidget->rowCount(); ++row) {
        ui->tableWidget->setItem(row, 3, new QTableWidgetItem(""));
    }
}

void MainWindow::calculateEfd() {
    double r1 = ui->edtR1->text().toDouble();
    double r2 = ui->edtR2->text().toDouble();
    if (r1 <= 0 || r2 <= 0) {
        QMessageBox::critical(this, tr("Error"), tr("r1 or r2 is less or equal to zero"));
        return;
    }
    try {
        clearEfdColumn();
        auto [energies, n1, n2] = readTable();
        auto efd = calculateDetectorEffectiveCenter(energies, n1, n2, r1, r2);
        for (int i = 0; i < static_cast<int>(efd.size()); ++i) {
            ui->tableWidget->setItem(i, 3, new QTableWidgetItem(QString::number(efd[i], 'f', 2)));
        }
    } catch (const std::exception& e) {
        QMessageBox::critical(this, tr("Error"), e.what());
    }
}

void MainWindow::saveDataToFile() {
    QString file_name = QFileDialog::getSaveFileName(this, tr("Save data"), "", tr("Text files (*.txt)"));
    if (file_name.isEmpty()) {
        return;
    }
    try {
        double r1 = ui->edtR1->text().toDouble();
        double r2 = ui->edtR2->text().toDouble();
        auto [energies, n1, n2] = readTable();
        serialize_data::saveDataToFile(file_name.toStdString(), energies, n1, n2, r1, r2);
    } catch (const std::exception& e) {
        QMessageBox::critical(this, tr("Error"), e.what());
    }
}

void MainWindow::openDataFromFile() {
    QString file_name = QFileDialog::getOpenFileName(this, tr("Open data"), "", tr("Text files (*.txt)"));
    if (file_name.isEmpty()) {
        return;
    }
    try {
        clearTable();
        double r1, r2;
        std::vector<double> energies, n1, n2;
        try {
            serialize_data::openDataFromFile(file_name.toStdString(), r1, r2, energies, n1, n2);
        } catch (const std::exception& e) {
            QMessageBox::critical(this, tr("Error"), e.what());
            return;
        }
        ui->edtR1->setText(QString::number(r1));
        ui->edtR2->setText(QString::number(r2));
        writeTable(energies, n1, n2);
    } catch (const std::exception& e) {
        QMessageBox::critical(this, tr("Error"), e.what());
    }
}

void MainWindow::saveEfdToFile() {
    QString file_name = QFileDialog::getSaveFileName(this, tr("Save EFD"), "", tr("Efd files (*.efd)"));
    if (file_name.isEmpty()) {
        return;
    }
    try {
        auto energies = std::get<0>(readTable());
        auto efd = readEfdFromTable();
        serialize_data::sortAndCheck(energies, efd);
        serialize_data::saveEfdToFile(file_name.toStdString(), energies, efd);
    } catch (const std::exception& e) {
        QMessageBox::critical(this, tr("Error"), e.what());
    }
}

void MainWindow::writeTable(const std::vector<double>& energies, const std::vector<double>& n1,
        const std::vector<double>& n2)
{
    ui->tableWidget->setRowCount(static_cast<int>(energies.size()));
    for (int i = 0; i < static_cast<int>(energies.size()); ++i) {
        ui->tableWidget->setItem(i, 0, new QTableWidgetItem(QString::number(energies[i])));
        ui->tableWidget->setItem(i, 1, new QTableWidgetItem(QString::number(n1[i])));
        ui->tableWidget->setItem(i, 2, new QTableWidgetItem(QString::number(n2[i])));
    }
}

void MainWindow::showAboutDialog() {
    QMessageBox::about(this, tr("Detector effective center calculator"),
        tr("Detector effective center calculator calculates distances to the detector effective center. "\
            "Saved efd-file can be used in the LSRM SpectraLine software"));
}
