#include "mainwindow.h"

#include <QApplication>
#include <QComboBox>
#include <QFileDialog>
#include <QFrame>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPixmap>
#include <QPushButton>
#include <QResizeEvent>
#include <QSize>
#include <QStringList>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QVariant>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUi();
    connectSignals();
}

void MainWindow::setupUi()
{
    setWindowTitle(QStringLiteral("菜品识别软件框架"));
    resize(960, 640);

    auto *centralWidget = new QWidget(this);
    auto *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(16, 16, 16, 16);
    mainLayout->setSpacing(12);

    auto *topLayout = new QHBoxLayout();

    m_selectButton = new QPushButton(QStringLiteral("选择图片"), this);
    m_recognizeButton = new QPushButton(QStringLiteral("开始识别"), this);
    m_recognizeButton->setEnabled(false);

    m_modeComboBox = new QComboBox(this);
    m_modeComboBox->addItem(QStringLiteral("HTTP 服务模式"), static_cast<int>(RecognitionMode::HttpService));
    m_modeComboBox->addItem(QStringLiteral("本地模型模式"), static_cast<int>(RecognitionMode::LocalModel));

    topLayout->addWidget(m_selectButton);
    topLayout->addWidget(m_recognizeButton);
    topLayout->addStretch();
    topLayout->addWidget(new QLabel(QStringLiteral("识别模式："), this));
    topLayout->addWidget(m_modeComboBox);

    m_pathLabel = new QLabel(QStringLiteral("尚未选择图片"), this);
    m_pathLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);

    auto *previewGroup = new QGroupBox(QStringLiteral("图片预览"), this);
    auto *previewLayout = new QVBoxLayout(previewGroup);
    m_previewLabel = new QLabel(QStringLiteral("请选择一张菜品图片"), this);
    m_previewLabel->setAlignment(Qt::AlignCenter);
    m_previewLabel->setMinimumHeight(320);
    m_previewLabel->setFrameShape(QFrame::StyledPanel);
    m_previewLabel->setScaledContents(false);
    previewLayout->addWidget(m_previewLabel);

    auto *resultGroup = new QGroupBox(QStringLiteral("识别结果"), this);
    auto *resultLayout = new QVBoxLayout(resultGroup);
    m_resultTextEdit = new QTextEdit(this);
    m_resultTextEdit->setReadOnly(true);
    m_resultTextEdit->setPlainText(QStringLiteral("等待识别。"));
    resultLayout->addWidget(m_resultTextEdit);

    mainLayout->addLayout(topLayout);
    mainLayout->addWidget(m_pathLabel);
    mainLayout->addWidget(previewGroup, 3);
    mainLayout->addWidget(resultGroup, 2);

    setCentralWidget(centralWidget);
}

void MainWindow::connectSignals()
{
    // UI 事件只转发到控制器，不直接依赖任何具体识别后端。
    connect(m_selectButton, &QPushButton::clicked, this, &MainWindow::onSelectImageClicked);
    connect(m_recognizeButton, &QPushButton::clicked, this, &MainWindow::onRecognizeClicked);
    connect(m_modeComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onModeChanged);
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);

    // 窗口尺寸变化后重新缩放预览图，保证图片完整显示在预览区域内。
    if (!m_currentImagePath.isEmpty()) {
        updatePreview(m_currentImagePath);
    }
}

void MainWindow::onSelectImageClicked()
{
    const QString imagePath = QFileDialog::getOpenFileName(
        this,
        QStringLiteral("选择菜品图片"),
        QString(),
        QStringLiteral("图片文件 (*.png *.jpg *.jpeg *.bmp);;所有文件 (*.*)"));

    if (imagePath.isEmpty()) {
        return;
    }

    m_currentImagePath = imagePath;
    m_pathLabel->setText(QStringLiteral("当前图片：%1").arg(imagePath));
    m_recognizeButton->setEnabled(true);
    m_resultTextEdit->setPlainText(QStringLiteral("图片已选择，等待识别。"));

    updatePreview(imagePath);
}

void MainWindow::onRecognizeClicked()
{
    if (m_currentImagePath.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("提示"), QStringLiteral("请先选择一张菜品图片。"));
        return;
    }

    m_resultTextEdit->setPlainText(QStringLiteral("正在识别，请稍候..."));
    QApplication::processEvents();

    const RecognitionResult result = m_controller.recognizeImage(m_currentImagePath);
    displayResult(result);
}

void MainWindow::onModeChanged(int index)
{
    const RecognitionMode mode = static_cast<RecognitionMode>(m_modeComboBox->itemData(index).toInt());
    m_controller.setRecognitionMode(mode);

    // 模式切换只更新配置；实际识别器会在下一次识别时由 RecognizerFactory 创建。
    m_resultTextEdit->setPlainText(QStringLiteral("当前识别模式：%1").arg(m_controller.config().recognitionModeName()));
}

void MainWindow::updatePreview(const QString &imagePath)
{
    const QPixmap pixmap(imagePath);
    if (pixmap.isNull()) {
        m_previewLabel->setPixmap(QPixmap());
        m_previewLabel->setText(QStringLiteral("图片预览失败"));
        return;
    }

    const QSize targetSize = QSize(m_previewLabel->width() - 16,
                                   m_previewLabel->height() - 16).expandedTo(QSize(1, 1));
    m_previewLabel->setText(QString());
    m_previewLabel->setPixmap(pixmap.scaled(targetSize, Qt::KeepAspectRatio, Qt::SmoothTransformation));
}

void MainWindow::displayResult(const RecognitionResult &result)
{
    QStringList lines;
    lines << QStringLiteral("后端：%1").arg(result.backendName);

    if (!result.isSuccess) {
        lines << QStringLiteral("状态：未完成/失败");
        lines << QStringLiteral("原因：%1").arg(result.errorMessage);
        lines << QStringLiteral("");
        lines << QStringLiteral("说明：当前框架只验证调用链，真实识别逻辑需要在对应识别器中补充。");
        m_resultTextEdit->setPlainText(lines.join(QStringLiteral("\n")));
        return;
    }

    lines << QStringLiteral("状态：成功");
    lines << QStringLiteral("菜品名称：%1").arg(result.dishName);
    lines << QStringLiteral("置信度：%1%").arg(result.confidence * 100.0, 0, 'f', 2);

    if (!result.candidates.isEmpty()) {
        lines << QStringLiteral("");
        lines << QStringLiteral("候选结果：");
        for (const DishCandidate &candidate : result.candidates) {
            lines << QStringLiteral("- %1：%2%")
                         .arg(candidate.name)
                         .arg(candidate.confidence * 100.0, 0, 'f', 2);
        }
    }

    m_resultTextEdit->setPlainText(lines.join(QStringLiteral("\n")));
}
