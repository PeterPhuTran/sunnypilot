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
void car_err_fun(double *nom_x, double *delta_x, double *out_5338539537467249660);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_9051106561155768401);
void car_H_mod_fun(double *state, double *out_6056943757456444737);
void car_f_fun(double *state, double dt, double *out_705784528218461978);
void car_F_fun(double *state, double dt, double *out_8947584327419905805);
void car_h_25(double *state, double *unused, double *out_2254220722034703808);
void car_H_25(double *state, double *unused, double *out_3196612090340869642);
void car_h_24(double *state, double *unused, double *out_271697475624632785);
void car_H_24(double *state, double *unused, double *out_1023962491335370076);
void car_h_30(double *state, double *unused, double *out_4185794200589335996);
void car_H_30(double *state, double *unused, double *out_3067273143197629572);
void car_h_26(double *state, double *unused, double *out_2826166669579966168);
void car_H_26(double *state, double *unused, double *out_544891228533186582);
void car_h_27(double *state, double *unused, double *out_8002831971529567978);
void car_H_27(double *state, double *unused, double *out_892509831397204661);
void car_h_29(double *state, double *unused, double *out_1729836553144526340);
void car_H_29(double *state, double *unused, double *out_820852895472346372);
void car_h_28(double *state, double *unused, double *out_7332927978418735539);
void car_H_28(double *state, double *unused, double *out_1142777376092979879);
void car_h_31(double *state, double *unused, double *out_362684964594470021);
void car_H_31(double *state, double *unused, double *out_3227258052217830070);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}