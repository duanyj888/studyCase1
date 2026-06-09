#ifndef IMAGEDATA_H
#define IMAGEDATA_H

#include <QImage>
#include <QSize>
#include <QString>

// 图片输入数据：封装 UI 传入的图片路径、解码后的 QImage 以及基础元信息。
class ImageData
{
public:
    explicit ImageData(const QString &imagePath = QString());

    // 加载并解码图片。当前只做输入校验和 QImage 读取，不做预处理。
    bool load();

    bool isValid() const;
    QString path() const;
    const QImage &image() const;
    QSize size() const;
    qint64 fileSizeBytes() const;
    QString format() const;
    QString lastError() const;

private:
    QString m_path;
    QImage m_image;
    qint64 m_fileSizeBytes;
    QString m_format;
    QString m_lastError;
};

#endif // IMAGEDATA_H
