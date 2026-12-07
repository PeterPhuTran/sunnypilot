#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3031989377508498878);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7962495483210673319);
void pose_H_mod_fun(double *state, double *out_4406747967690405040);
void pose_f_fun(double *state, double dt, double *out_6968510311653016679);
void pose_F_fun(double *state, double dt, double *out_4968396909754683074);
void pose_h_4(double *state, double *unused, double *out_3473330481767618507);
void pose_H_4(double *state, double *unused, double *out_8887477720980065841);
void pose_h_10(double *state, double *unused, double *out_5840392467616351208);
void pose_H_10(double *state, double *unused, double *out_721610956022495061);
void pose_h_13(double *state, double *unused, double *out_3355286486449602775);
void pose_H_13(double *state, double *unused, double *out_5675203895647733040);
void pose_h_14(double *state, double *unused, double *out_8869001503921146619);
void pose_H_14(double *state, double *unused, double *out_6476477920434113479);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}