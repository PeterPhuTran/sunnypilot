#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_123171153570584636);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7108109453901944979);
void pose_H_mod_fun(double *state, double *out_5860637326007127590);
void pose_f_fun(double *state, double dt, double *out_2642635763429880619);
void pose_F_fun(double *state, double dt, double *out_3216622342893282823);
void pose_h_4(double *state, double *unused, double *out_4623240170406520960);
void pose_H_4(double *state, double *unused, double *out_3083724340050693752);
void pose_h_10(double *state, double *unused, double *out_7228063894277699179);
void pose_H_10(double *state, double *unused, double *out_3730352189753349300);
void pose_h_13(double *state, double *unused, double *out_2009578574573568644);
void pose_H_13(double *state, double *unused, double *out_6917479803353217776);
void pose_h_14(double *state, double *unused, double *out_1894615156720948793);
void pose_H_14(double *state, double *unused, double *out_6166512772346066048);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}