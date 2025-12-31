#include "AnalyzeClient.h"
#include <QtWidgets/QLabel>
#include "memory.h"

AnalyzeClient::AnalyzeClient(QWidget* parent) : QMainWindow(parent)
{
    m_memory = new Memory(this);  // Create Memory as a child

    setWindowTitle("Memory Scanner");
    resize(600, 400);

    QWidget* central = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(central);

    layout->addWidget(new QLabel("Process Name:"));
    m_processInput = new QLineEdit(this);
    m_processInput->setText("spotify.exe");
    layout->addWidget(m_processInput);

    layout->addWidget(new QLabel("Value to Search:"));
    m_valueInput = new QLineEdit(this);
    layout->addWidget(m_valueInput);

    m_firstScanBtn = new QPushButton("First Scan", this);
    m_nextScanBtn = new QPushButton("Next Scan", this);
    m_nextScanBtn->setEnabled(false);

    layout->addWidget(m_firstScanBtn);
    layout->addWidget(m_nextScanBtn);

    m_resultsList = new QListWidget(this);
    layout->addWidget(m_resultsList);

    setCentralWidget(central);

    // Pass the UI elements to Memory
    m_memory->setUIElements(m_processInput, m_valueInput, m_firstScanBtn,
        m_nextScanBtn, m_resultsList);

    // Fixed connect syntax
    connect(m_firstScanBtn, &QPushButton::clicked, m_memory, &Memory::onFirstScan);
    connect(m_nextScanBtn, &QPushButton::clicked, m_memory, &Memory::onNextScan);
}


