#pragma once
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>

class Memory;
class AnalyzeClient : public QMainWindow
{
    Q_OBJECT

public:
    AnalyzeClient(QWidget* parent = nullptr);

private:
    Memory* m_memory; 
    QLineEdit* m_processInput;
    QLineEdit* m_valueInput;
    QPushButton* m_firstScanBtn;
    QPushButton* m_nextScanBtn;
    QListWidget* m_resultsList;
};