#ifndef BAS_H
#define BAS_H

#include <QString>

class BAS {
public:
    BAS();
    BAS(const QString& name,
        double t_charge,      // Время заряда [мин]
        double v_cruise,      // Крейсерская скорость [м/с]
        double v_vertical,    // Вертикальная скорость [м/с]
        double d_turn,        // Диаметр разворота [м]
        double p_sensor_ok,   // Размер пикселя ОК сенсора [мкм]
        double f_ok,          // Фокусное расстояние ОК [мм]
        double alpha_ok,      // Угол обзора ОК [градусы]
        double p_sensor_tk,   // Размер пикселя ТК сенсора [мкм]
        double f_tk,          // Фокусное расстояние ТК [мм]
        double alpha_tk,      // Угол обзора ТК [градусы]
        bool has_recco,       // Установка RECCO
        double c_hour,        // Стоимость час [руб/ч]
        double c_operator,    // Стоимость оператора [руб/ч]
        double c_initial);    // Начальная стоимость [руб]

    // Getters
    QString getName() const { return name; }
    double getChargeTime() const { return t_charge; }
    double getCruiseSpeed() const { return v_cruise; }
    double getVerticalSpeed() const { return v_vertical; }
    double getTurnDiameter() const { return d_turn; }
    double getSensorPixelOK() const { return p_sensor_ok; }
    double getFocalLengthOK() const { return f_ok; }
    double getViewAngleOK() const { return alpha_ok; }
    double getSensorPixelTK() const { return p_sensor_tk; }
    double getFocalLengthTK() const { return f_tk; }
    double getViewAngleTK() const { return alpha_tk; }
    bool hasRECCO() const { return has_recco; }
    double getHourlyCost() const { return c_hour; }
    double getOperatorCost() const { return c_operator; }
    double getInitialCost() const { return c_initial; }

    // Setters
    void setName(const QString& n) { name = n; }
    void setChargeTime(double t) { t_charge = t; }
    void setCruiseSpeed(double v) { v_cruise = v; }
    void setVerticalSpeed(double v) { v_vertical = v; }
    void setTurnDiameter(double d) { d_turn = d; }
    void setSensorPixelOK(double p) { p_sensor_ok = p; }
    void setFocalLengthOK(double f) { f_ok = f; }
    void setViewAngleOK(double a) { alpha_ok = a; }
    void setSensorPixelTK(double p) { p_sensor_tk = p; }
    void setFocalLengthTK(double f) { f_tk = f; }
    void setViewAngleTK(double a) { alpha_tk = a; }
    void setRECCO(bool has) { has_recco = has; }
    void setHourlyCost(double c) { c_hour = c; }
    void setOperatorCost(double c) { c_operator = c; }
    void setInitialCost(double c) { c_initial = c; }

private:
    QString name;
    double t_charge;      // [мин]
    double v_cruise;      // [м/с]
    double v_vertical;    // [м/с]
    double d_turn;        // [м]
    double p_sensor_ok;   // [мкм]
    double f_ok;          // [мм]
    double alpha_ok;      // [градусы]
    double p_sensor_tk;   // [мкм]
    double f_tk;          // [мм]
    double alpha_tk;      // [градусы]
    bool has_recco;
    double c_hour;        // [руб/ч]
    double c_operator;    // [руб/ч]
    double c_initial;     // [руб]
};

#endif // BAS_H
