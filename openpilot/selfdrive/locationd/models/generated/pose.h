#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_1277089689434648517);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3441798519387189957);
void pose_H_mod_fun(double *state, double *out_1104147086694277025);
void pose_f_fun(double *state, double dt, double *out_6023923951671917457);
void pose_F_fun(double *state, double dt, double *out_4378161179752583858);
void pose_h_4(double *state, double *unused, double *out_4138800665812071367);
void pose_H_4(double *state, double *unused, double *out_6952228893446235746);
void pose_h_10(double *state, double *unused, double *out_6610440440203971921);
void pose_H_10(double *state, double *unused, double *out_7082222131796527657);
void pose_h_13(double *state, double *unused, double *out_2159140317515969440);
void pose_H_13(double *state, double *unused, double *out_3739955068113902945);
void pose_h_14(double *state, double *unused, double *out_895796900011398287);
void pose_H_14(double *state, double *unused, double *out_2988988037106751217);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}