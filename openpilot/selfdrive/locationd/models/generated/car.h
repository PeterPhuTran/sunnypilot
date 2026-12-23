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
void car_err_fun(double *nom_x, double *delta_x, double *out_849359401214677918);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1466248466861912469);
void car_H_mod_fun(double *state, double *out_1910485976294659521);
void car_f_fun(double *state, double dt, double *out_5835126689051797479);
void car_F_fun(double *state, double dt, double *out_7576587655974225801);
void car_h_25(double *state, double *unused, double *out_96045051028471652);
void car_H_25(double *state, double *unused, double *out_4547042901310085715);
void car_h_24(double *state, double *unused, double *out_5192990896441700460);
void car_H_24(double *state, double *unused, double *out_3134014653271676878);
void car_h_30(double *state, double *unused, double *out_362156311130090010);
void car_H_30(double *state, double *unused, double *out_2028709942802837088);
void car_h_26(double *state, double *unused, double *out_5856323144653809996);
void car_H_26(double *state, double *unused, double *out_8288546220184141939);
void car_h_27(double *state, double *unused, double *out_8892354515294468792);
void car_H_27(double *state, double *unused, double *out_194884128381106129);
void car_h_29(double *state, double *unused, double *out_6761197828543939156);
void car_H_29(double *state, double *unused, double *out_1518478598488444904);
void car_h_28(double *state, double *unused, double *out_1158106403269729957);
void car_H_28(double *state, double *unused, double *out_6600877615557975478);
void car_h_31(double *state, double *unused, double *out_253231719379600797);
void car_H_31(double *state, double *unused, double *out_8914754322417493415);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}