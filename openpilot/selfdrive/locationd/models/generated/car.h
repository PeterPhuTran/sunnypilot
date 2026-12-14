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
void car_err_fun(double *nom_x, double *delta_x, double *out_1029886427456313407);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5046217272942151914);
void car_H_mod_fun(double *state, double *out_2094205465331735672);
void car_f_fun(double *state, double dt, double *out_7739320085276005821);
void car_F_fun(double *state, double dt, double *out_9084021962312276891);
void car_h_25(double *state, double *unused, double *out_7496068449800380318);
void car_H_25(double *state, double *unused, double *out_7098982760580501565);
void car_h_24(double *state, double *unused, double *out_8897850427715055526);
void car_H_24(double *state, double *unused, double *out_5220540810967367854);
void car_h_30(double *state, double *unused, double *out_8342978656050046852);
void car_H_30(double *state, double *unused, double *out_4580649802073252938);
void car_h_26(double *state, double *unused, double *out_1943937138636197706);
void car_H_26(double *state, double *unused, double *out_7606257994254993827);
void car_h_27(double *state, double *unused, double *out_1825929744702820962);
void car_H_27(double *state, double *unused, double *out_6755413113873677849);
void car_h_29(double *state, double *unused, double *out_9160255564757842329);
void car_H_29(double *state, double *unused, double *out_4070418457758860754);
void car_h_28(double *state, double *unused, double *out_4430335065511518613);
void car_H_28(double *state, double *unused, double *out_9152817474828391328);
void car_h_31(double *state, double *unused, double *out_6670416344012537462);
void car_H_31(double *state, double *unused, double *out_6980049892021642351);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}