#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3185261032155722407);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8574306497444685668);
void pose_H_mod_fun(double *state, double *out_1656195111553657874);
void pose_f_fun(double *state, double dt, double *out_716836862390370116);
void pose_F_fun(double *state, double dt, double *out_2899707041170613230);
void pose_h_4(double *state, double *unused, double *out_359545807244198149);
void pose_H_4(double *state, double *unused, double *out_7504276918305616595);
void pose_h_10(double *state, double *unused, double *out_1695265772759771588);
void pose_H_10(double *state, double *unused, double *out_6542814855781867943);
void pose_h_13(double *state, double *unused, double *out_1001214649643327859);
void pose_H_13(double *state, double *unused, double *out_4292003092973283794);
void pose_h_14(double *state, double *unused, double *out_6130992286329789380);
void pose_H_14(double *state, double *unused, double *out_7939393444950500194);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}