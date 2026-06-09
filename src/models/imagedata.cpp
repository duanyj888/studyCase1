#include "imagedata.h"

#include <QFileInfo>
#include <QImageReader>

ImageData::ImageData(const QString &imagePath)
    : m_path(imagePath),
      m_fileSizeBytes(0)
{
}

bool ImageData::load()
{
    m_lastError.clear();
    m_image = QImage();
    m_fileSizeBytes = 0;
    m_format.clear();

    if (m_path.trimmed().isEmpty()) {
        m_lastError = QStringLiteral("图片路径为空。");
        return false;
    }

    const QFileInfo fileInfo(m_path);
    if (!fileInfo.exists() || !fileInfo.isFile()) {
        m_lastError = QStringLiteral("图片文件不存在：%1").arg(m_path);
        return false;
    }

    // QImageReader 负责图片解码；后续可在这里加入缩放、裁剪、归一化等预处理。
    QImageReader reader(m_path);
    reader.setAutoTransform(true);

    m_format = QString::fromLatin1(reader.format());
    const QImage decodedImage = reader.read();
    if (decodedImage.isNull()) {
        m_lastError = QStringLiteral("图片读取失败：%1").arg(reader.errorString());
        return false;
    }

    m_image = decodedImage;
    m_fileSizeBytes = fileInfo.size();
    return true;
}

bool ImageData::isValid() const
{
    return !m_path.isEmpty() && !m_image.isNull();
}

QString ImageData::path() const
{
    return m_path;
}

const QImage &ImageData::image() const
{
    return m_image;
}

QSize ImageData::size() const
{
    return m_image.size();
}

qint64 ImageData::fileSizeBytes() const
{
    return m_fileSizeBytes;
}

QString ImageData::format() const
{
    return m_format;
}

QString ImageData::lastError() const
{
    return m_lastError;
}
