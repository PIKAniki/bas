#include "bas.h"

BAS::BAS()
    : name("Unknown"), t_charge(0), v_cruise(0), v_vertical(0),
      d_turn(0), p_sensor_ok(0), f_ok(0), alpha_ok(0),
      p_sensor_tk(0), f_tk(0), alpha_tk(0), has_recco(false),
      c_hour(0), c_operator(0), c_initial(0) {
}

BAS::BAS(const QString& name,
         double t_charge,
         double v_cruise,
         double v_vertical,
         double d_turn,
         double p_sensor_ok,
         double f_ok,
         double alpha_ok,
         double p_sensor_tk,
         double f_tk,
         double alpha_tk,
         bool has_recco,
         double c_hour,
         double c_operator,
         double c_initial)
    : name(name), t_charge(t_charge), v_cruise(v_cruise),
      v_vertical(v_vertical), d_turn(d_turn),
      p_sensor_ok(p_sensor_ok), f_ok(f_ok), alpha_ok(alpha_ok),
      p_sensor_tk(p_sensor_tk), f_tk(f_tk), alpha_tk(alpha_tk),
      has_recco(has_recco), c_hour(c_hour),
      c_operator(c_operator), c_initial(c_initial) {
}
