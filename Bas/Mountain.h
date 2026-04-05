#ifndef MOUNTAIN_H
#define MOUNTAIN_H

#include <QString>
#include <QMap>

class Mountain {
public:
    Mountain();
    Mountain(int id, const QString& name);

    // Основные параметры
    int getId() const { return id; }
    QString getName() const { return name; }
    double getHeight() const { return height; }
    double getArea() const { return area; }
    double getKkontr() const {return Kkontr; }
    double getKtermo() const {return Ktermo; }
    double getKperek() const { return Kperek; }
    double getDbaz() const { return Dbaz; }
    double getDeltaH() const { return deltaH; }
    double getLambda() const { return lambda; }

    void setId(int i) { id = i; }
    void setName(const QString& n) { name = n; }
    void setHeight(double h) { height = h; }
    void setArea(double a) { area = a; }
    void setKkontr(double k) { Kkontr = k; }
    void setKtermo(double k) { Ktermo = k; }
    void setKperek(double k) { Kperek = k; }
    void setDbaz(double d) { Dbaz = d; }
    void setDeltaH(double h) { deltaH = h; }
    void setLambda(double l) {lambda = l; }


    // Дополнительные параметры (гибкая структура)
    void setParameter(const QString& key, double value);
    double getParameter(const QString& key, double defaultValue = 0.0) const;
    bool hasParameter(const QString& key) const;

    QMap<QString, double> getAllParameters() const { return additionalParams; }

private:
    int id;
    QString name;
    double height;  // h [м]
    double area;    // S [км²]
    double Kkontr;    // 𝑘_контр
    double Ktermo; // 𝑘_термоконтр
    double Kperek; // 𝑘_перекрытия
    double Dbaz; // 𝐷_баз [м]
    double deltaH; // ∆𝐻[м]
    double lambda; // "λ"


    // Дополнительные параметры из CSV
    QMap<QString, double> additionalParams;
};

#endif // MOUNTAIN_H
