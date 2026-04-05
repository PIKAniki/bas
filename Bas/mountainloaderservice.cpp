#include "mountainloaderservice.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QLocale>

MountainLoaderService::MountainLoaderService() {
}

QVector<Mountain> MountainLoaderService::loadFromCSV(const QString& filePath) {
    QVector<Mountain> mountains;
    QFile file(filePath);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Невозможно открыть файл:" << filePath;
        return mountains;
    }

    QTextStream in(&file);
    in.setCodec("UTF-8");
    QStringList headers;
    bool firstLine = true;
    int lineNumber = 0;

    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        lineNumber++;

        if (line.isEmpty()) continue;

        if (firstLine) {
            headers = parseCSVLine(line);
            firstLine = false;
            continue;
        }

        QStringList fields = parseCSVLine(line);
        if (fields.size() != headers.size()) {
            qWarning() << "Line" << lineNumber << ": количество полей не совпадает с ожидаемым";
            continue;
        }

        Mountain mountain = parseMountainFromCSV(fields, headers);
        if (validateMountainData(mountain)) {
            mountains.append(mountain);
        } else {
            qWarning() << "Невалидные данные горы в строчке: " << lineNumber;
        }
    }

    file.close();
    return mountains;
}

QVector<Mountain> MountainLoaderService::loadTestData() {
    QVector<Mountain> mountains;

    // Тестовая гора 1
    Mountain m1(1, "Эльбрус");
    m1.setHeight(5642);
    m1.setArea(5000000); // 5 км²
    m1.setParameter("slope_angle", 35.0);
    m1.setParameter("vegetation_density", 0.3);
    mountains.append(m1);

    // Тестовая гора 2
    Mountain m2(2, "Казбек");
    m2.setHeight(5033);
    m2.setArea(3500000); // 3.5 км²
    m2.setParameter("slope_angle", 40.0);
    m2.setParameter("vegetation_density", 0.2);
    mountains.append(m2);

    // Тестовая гора 3
    Mountain m3(3, "Белуха");
    m3.setHeight(4509);
    m3.setArea(4200000); // 4.2 км²
    m3.setParameter("slope_angle", 30.0);
    m3.setParameter("vegetation_density", 0.4);
    mountains.append(m3);

    // Тестовая гора 4
    Mountain m4(4, "Народная");
    m4.setHeight(1895);
    m4.setArea(2000000); // 2 км²
    m4.setParameter("slope_angle", 25.0);
    m4.setParameter("vegetation_density", 0.6);
    mountains.append(m4);

    return mountains;
}

bool MountainLoaderService::validateMountainData(const Mountain& mountain) {
    return mountain.getHeight() > 0 && mountain.getArea() > 0;
}

QStringList MountainLoaderService::parseCSVLine(const QString& line) {
    QStringList result;
    QString current;
    bool inQuotes = false;

    for (int i = 0; i < line.length(); i++) {
        QChar c = line[i];

        if (c == '"') {
            inQuotes = !inQuotes;
        } else if (c == ',' && !inQuotes) {
            result.append(current.trimmed());
            current.clear();
        } else {
            current.append(c);
        }
    }

    result.append(current.trimmed());
    return result;
}

Mountain MountainLoaderService::parseMountainFromCSV(const QStringList& fields, const QStringList& headers) {
    Mountain mountain;
    QLocale cLocale = QLocale::c();
    for (int i = 0; i < headers.size() && i < fields.size(); i++) {
        QString header = headers[i].toLower();
        QString value = fields[i];

        if (header == "id") {
            mountain.setId(value.toInt());
        } else if (header == "name") {
            mountain.setName(value);
        } else if (header == "height") {
            // Используем cLocale для гарантированного распознавания "3800.0" или "3800"
            mountain.setHeight(cLocale.toDouble(value));
        } else if (header == "area") {
            // Используем cLocale для гарантированного распознавания "50.0"
            mountain.setArea(cLocale.toDouble(value));
        } else if (header == "kontr") {
            mountain.setKkontr(cLocale.toDouble(value));
        } else if (header == "termo") {
            mountain.setKtermo(cLocale.toDouble(value));
        } else if (header == "perek") {
            mountain.setKperek(cLocale.toDouble(value));
        } else if (header == "dbaz") {
            mountain.setDbaz(cLocale.toDouble(value));
        } else if (header == "deltah") {
            mountain.setDeltaH(cLocale.toDouble(value));
        } else if (header == "lambda") {
            mountain.setLambda(cLocale.toDouble(value));
        } else {
            // Дополнительные параметры
            bool ok;
            double numValue = cLocale.toDouble(value, &ok); // Также используем cLocale здесь
            if (ok) {
                mountain.setParameter(header, numValue);
            }
        }
    }

    return mountain;
}
