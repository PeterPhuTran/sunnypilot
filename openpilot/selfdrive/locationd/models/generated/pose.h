#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_9153919351499531135);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5306381016020870488);
void pose_H_mod_fun(double *state, double *out_3789781355490564213);
void pose_f_fun(double *state, double dt, double *out_4467135311308108676);
void pose_F_fun(double *state, double dt, double *out_2941405120533565581);
void pose_h_4(double *state, double *unused, double *out_6424463489356898874);
void pose_H_4(double *state, double *unused, double *out_7064003434281513466);
void pose_h_10(double *state, double *unused, double *out_7137987518101723128);
void pose_H_10(double *state, double *unused, double *out_5555918392643788117);
void pose_h_13(double *state, double *unused, double *out_1786864274228284110);
void pose_H_13(double *state, double *unused, double *out_3851729608949180665);
void pose_h_14(double *state, double *unused, double *out_6748748927084533287);
void pose_H_14(double *state, double *unused, double *out_3100762577942028937);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}