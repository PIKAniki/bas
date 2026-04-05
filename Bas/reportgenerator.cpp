#include "reportgenerator.h"
#include <QLocale>

ReportGenerator::ReportGenerator() {
}

QString ReportGenerator::generateTextReport(const OperationResult& result) {
    QString report;

    report += createSeparator(70) + "\n";
    report += QString("    ОТЧЕТ ПО БАС: %1\n").arg(result.bas.getName());
    report += QString("    ГОРА: %1\n").arg(result.mountain.getName());
    report += createSeparator(70) + "\n\n";

    report += "ОСНОВНЫЕ РЕЗУЛЬТАТЫ:\n";
    report += createSeparator(70) + "\n";
    report += createTableRow("Вероятность выполнения операции", formatProbability(result.probability));
    report += createTableRow("Необходимое количество БАС", QString::number(result.basCount));
    report += createTableRow("Время выполнения операции", formatTime(result.operationTime));
    report += createTableRow("Общая стоимость операции", formatCost(result.totalCost));
    report += createTableRow("Эффективность затрат", formatCost(result.costEffectiveness) + "/prob");
    report += createSeparator(70) + "\n\n";

    report += "ХАРАКТЕРИСТИКИ БАС:\n";
    report += createSeparator(70) + "\n";
    report += createTableRow("Время заряда", QString::number(result.bas.getChargeTime()) + " мин");
    report += createTableRow("Крейсерская скорость", QString::number(result.bas.getCruiseSpeed()) + " м/с");
    report += createTableRow("Вертикальная скорость", QString::number(result.bas.getVerticalSpeed()) + " м/с");
    report += createTableRow("RECCO установка", result.bas.hasRECCO() ? "Да" : "Нет");
    report += createSeparator(70) + "\n\n";

    report += "ХАРАКТЕРИСТИКИ ГОРЫ:\n";
    report += createSeparator(70) + "\n";
    report += createTableRow("Высота", QString::number(result.mountain.getHeight()) + " м");
    report += createTableRow("Площадь", QString::number(result.mountain.getArea() / 1e6, 'f', 2) + " км²");
    report += createSeparator(70) + "\n";

    return report;
}

QString ReportGenerator::generateComparisonReport(const QVector<OperationResult>& results) {
    QString report;

    report += createSeparator(100) + "\n";
    report += "    СРАВНИТЕЛЬНЫЙ АНАЛИЗ БАС\n";
    report += createSeparator(100) + "\n\n";

    report += QString("%-25s | %10s | %8s | %12s | %15s\n")
              .arg("БАС")
              .arg("Вер-ть")
              .arg("Кол-во")
              .arg("Время")
              .arg("Стоимость");
    report += createSeparator(100) + "\n";

    for (const auto& result : results) {
        report += QString("%-25s | %10s | %8d | %12s | %15s\n")
                  .arg(result.bas.getName())
                  .arg(formatProbability(result.probability))
                  .arg(result.basCount)
                  .arg(formatTime(result.operationTime))
                  .arg(formatCost(result.totalCost));
    }

    report += createSeparator(100) + "\n";

    return report;
}

QString ReportGenerator::generateBestBASReport(const OperationResult& best,
                                               const QVector<OperationResult>& allResults) {
    QString report;

    report += "\n" + createSeparator(70) + "\n";
    report += "    РЕКОМЕНДУЕМЫЙ БАС\n";
    report += createSeparator(70) + "\n\n";

    report += QString("Лучший выбор: %1\n\n").arg(best.bas.getName());

    report += "ПРЕИМУЩЕСТВА:\n";

    // Найти лучшие показатели
    double maxProb = best.probability;
    double minCost = best.totalCost;
    double minTime = best.operationTime;

    for (const auto& result : allResults) {
        if (result.probability > maxProb) maxProb = result.probability;
        if (result.totalCost < minCost) minCost = result.totalCost;
        if (result.operationTime < minTime) minTime = result.operationTime;
    }

    if (best.probability >= maxProb * 0.95) {
        report += "  • Высокая вероятность успешного выполнения\n";
    }
    if (best.totalCost <= minCost * 1.1) {
        report += "  • Наиболее экономичное решение\n";
    }
    if (best.operationTime <= minTime * 1.1) {
        report += "  • Быстрое выполнение операции\n";
    }
    report += "  • Оптимальное соотношение цена/качество\n";

    report += "\n" + createSeparator(70) + "\n";

    return report;
}

QString ReportGenerator::formatTime(double minutes) {
    int hours = static_cast<int>(minutes / 60);
    int mins = static_cast<int>(minutes) % 60;

    if (hours > 0) {
        return QString("%1ч %2мин").arg(hours).arg(mins);
    } else {
        return QString("%1 мин").arg(static_cast<int>(minutes));
    }
}

QString ReportGenerator::formatCost(double rubles) {
    QLocale locale(QLocale::Russian);
    return locale.toCurrencyString(rubles, "₽");
}

QString ReportGenerator::formatProbability(double prob) {
    return QString("%1%").arg(prob * 100, 0, 'f', 1);
}

QString ReportGenerator::createSeparator(int length) {
    return QString(length, '=');
}

QString ReportGenerator::createTableRow(const QString& label, const QString& value, int width) {
    int dotCount = width - label.length() - value.length() - 2;
    if (dotCount < 1) dotCount = 1;

    return QString("%1 %2 %3\n")
           .arg(label)
           .arg(QString(dotCount, '.'))
           .arg(value);
}
