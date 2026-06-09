#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "app/appcontroller.h"
#include "models/recognitionresult.h"

#include <QMainWindow>
#include <QString>

class QComboBox;
class QLabel;
class QPushButton;
class QTextEdit;
class QResizeEvent;

// 主窗口：负责图片选择、预览、触发识别和展示结果，不直接调用识别算法。
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void setupUi();
    void connectSignals();
    void onSelectImageClicked();
    void onRecognizeClicked();
    void onModeChanged(int index);
    void updatePreview(const QString &imagePath);
    void displayResult(const RecognitionResult &result);

    AppController m_controller;
    QString m_currentImagePath;

    QLabel *m_previewLabel = nullptr;
    QLabel *m_pathLabel = nullptr;
    QComboBox *m_modeComboBox = nullptr;
    QPushButton *m_selectButton = nullptr;
    QPushButton *m_recognizeButton = nullptr;
    QTextEdit *m_resultTextEdit = nullptr;
};

#endif // MAINWINDOW_H
