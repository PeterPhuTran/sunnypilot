#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7561766220343272824);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8408252922263136312);
void pose_H_mod_fun(double *state, double *out_8170455992515732280);
void pose_f_fun(double *state, double dt, double *out_5357715841887330231);
void pose_F_fun(double *state, double dt, double *out_6851607585438007019);
void pose_h_4(double *state, double *unused, double *out_4262139769934675404);
void pose_H_4(double *state, double *unused, double *out_3194041796762622185);
void pose_h_10(double *state, double *unused, double *out_6023935731410432466);
void pose_H_10(double *state, double *unused, double *out_499395875428807034);
void pose_h_13(double *state, double *unused, double *out_7920538221569295287);
void pose_H_13(double *state, double *unused, double *out_7642071068630228502);
void pose_h_14(double *state, double *unused, double *out_2103956035583148795);
void pose_H_14(double *state, double *unused, double *out_7157282653102106714);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}