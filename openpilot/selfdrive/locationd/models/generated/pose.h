#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_2518049210845615374);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2755207038947390240);
void pose_H_mod_fun(double *state, double *out_6204315815235754507);
void pose_f_fun(double *state, double dt, double *out_3663143979824986218);
void pose_F_fun(double *state, double dt, double *out_4571629892392166330);
void pose_h_4(double *state, double *unused, double *out_3075251833360823692);
void pose_H_4(double *state, double *unused, double *out_356234008483795786);
void pose_h_10(double *state, double *unused, double *out_6480937781888301917);
void pose_H_10(double *state, double *unused, double *out_4149501873649148089);
void pose_h_13(double *state, double *unused, double *out_7662763921635380582);
void pose_H_13(double *state, double *unused, double *out_3568507833816128587);
void pose_h_14(double *state, double *unused, double *out_2664141925041336229);
void pose_H_14(double *state, double *unused, double *out_4319474864823280315);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}