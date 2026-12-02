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
void car_err_fun(double *nom_x, double *delta_x, double *out_3392632126809328250);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2412120784647444554);
void car_H_mod_fun(double *state, double *out_6052892280251248477);
void car_f_fun(double *state, double dt, double *out_9073398793292557711);
void car_F_fun(double *state, double dt, double *out_6147280223985413399);
void car_h_25(double *state, double *unused, double *out_5764107788253792210);
void car_H_25(double *state, double *unused, double *out_6558226722451545189);
void car_h_24(double *state, double *unused, double *out_7078883566614115640);
void car_H_24(double *state, double *unused, double *out_4829363603274231120);
void car_h_30(double *state, double *unused, double *out_5909627612474447181);
void car_H_30(double *state, double *unused, double *out_4971827009766389672);
void car_h_26(double *state, double *unused, double *out_752941123093433680);
void car_H_26(double *state, double *unused, double *out_8583991381497205826);
void car_h_27(double *state, double *unused, double *out_7680963017794913761);
void car_H_27(double *state, double *unused, double *out_7146590321566814583);
void car_h_29(double *state, double *unused, double *out_9131594410423796928);
void car_H_29(double *state, double *unused, double *out_4461595665451997488);
void car_h_28(double *state, double *unused, double *out_7953228952644784472);
void car_H_28(double *state, double *unused, double *out_8902749391188023554);
void car_h_31(double *state, double *unused, double *out_2126658259999769860);
void car_H_31(double *state, double *unused, double *out_6588872684328505617);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}