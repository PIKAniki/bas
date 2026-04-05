#include "Mountain.h"

Mountain::Mountain()
    : id(0), name("Unknown"), height(0.0), area(0.0), Kkontr(0.0),
      Ktermo(0.0),
      Kperek(0.0),
      Dbaz(0.0),
      deltaH(0.0),
      lambda(0.0) {
}

Mountain::Mountain(int id, const QString& name)
    : id(id), name(name), height(0.0), area(0.0), Kkontr(0.0),
      Ktermo(0.0),
      Kperek(0.0),
      Dbaz(0.0),
      deltaH(0.0),
      lambda(0.0) {
}

void Mountain::setParameter(const QString& key, double value) {
    additionalParams[key] = value;
}

double Mountain::getParameter(const QString& key, double defaultValue) const {
    return additionalParams.value(key, defaultValue);
}

bool Mountain::hasParameter(const QString& key) const {
    return additionalParams.contains(key);
}
