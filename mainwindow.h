#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void clearTable();
    void addNewRow(int row, int column);
    void calculateEfd();
    void saveDataToFile();
    void openDataFromFile();
    void saveEfdToFile();
    void showAboutDialog();

private:
    Ui::MainWindow *ui;

    void retranslateTableHeaders();
    bool checkRow(int row);
    void clearEfdColumn();
    std::tuple<std::vector<double>, std::vector<double>, std::vector<double>> readTable();
    std::vector<double> readEfdFromTable();
    void writeTable(const std::vector<double>& energies, const std::vector<double>& n1,
        const std::vector<double>& n2);
};
#endif // MAINWINDOW_H
