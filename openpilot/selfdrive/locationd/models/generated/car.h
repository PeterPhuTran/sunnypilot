#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_5000055564347679634);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6903413007706435930);
void car_H_mod_fun(double *state, double *out_7684620469900864515);
void car_f_fun(double *state, double dt, double *out_8606021404354304050);
void car_F_fun(double *state, double dt, double *out_8526737907225778489);
void car_h_25(double *state, double *unused, double *out_4858401729339367459);
void car_H_25(double *state, double *unused, double *out_5858431778624022261);
void car_h_24(double *state, double *unused, double *out_8760589604408038845);
void car_H_24(double *state, double *unused, double *out_5145637702096813035);
void car_h_30(double *state, double *unused, double *out_6309033121968250626);
void car_H_30(double *state, double *unused, double *out_5987770725767262331);
void car_h_26(double *state, double *unused, double *out_3272247070523917941);
void car_H_26(double *state, double *unused, double *out_8846808976211473131);
void car_h_27(double *state, double *unused, double *out_8246475108484153594);
void car_H_27(double *state, double *unused, double *out_8162534037567687242);
void car_h_29(double *state, double *unused, double *out_1307359854307404981);
void car_H_29(double *state, double *unused, double *out_8570847309272313341);
void car_h_28(double *state, double *unused, double *out_5209689057039820909);
void car_H_28(double *state, double *unused, double *out_7912266492871912024);
void car_h_31(double *state, double *unused, double *out_8495851257593389809);
void car_H_31(double *state, double *unused, double *out_5827785816747061833);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}