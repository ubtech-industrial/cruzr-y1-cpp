// Hand-authored product frame constants (to be synced back to upstream ts2x/domain-model).
#pragma once

#include "rosa/spatial/Geometry.h"

namespace cruzry1::geometry {

// --- Reference / parent frames (ROS REP-103 / Y1 URDF) ---

/** Chassis base reference frame (navigation-board). */
inline const ::rosa::spatial::FrameId kFrameBaseLink = "base_link";
/** Torso lift platform reference frame (motion-board). */
inline const ::rosa::spatial::FrameId kFramePrismaticLink = "prismatic_link";
/** Left arm wrist pitch link reference frame (motion-board). */
inline const ::rosa::spatial::FrameId kFrameLeftWristPitchLink = "L_wrist_pitch_link";
/** Right arm wrist pitch link reference frame (motion-board). */
inline const ::rosa::spatial::FrameId kFrameRightWristPitchLink = "R_wrist_pitch_link";

// --- Upper-body calibrated child frames (motion-board StaticTransforms) ---

/** Head RGB-D color optical frame (parent: prismatic_link, source: arm-kinematics). */
inline const ::rosa::spatial::FrameId kFrameHeadRgbdOptical = "middle_camera_color_optical_frame";
/** Left wrist RGB-D color optical frame (parent: L_wrist_pitch_link, source: arm-kinematics). */
inline const ::rosa::spatial::FrameId kFrameLeftWristRgbdOptical = "left_camera_color_optical_frame";
/** Right wrist RGB-D color optical frame (parent: R_wrist_pitch_link, source: arm-kinematics). */
inline const ::rosa::spatial::FrameId kFrameRightWristRgbdOptical = "right_camera_color_optical_frame";

// --- Chassis calibrated child frames (navigation-board StaticTransforms) ---

/** Chassis front stereo left (Camera1) optical frame (parent: base_link, source: stereo-chassis-front-extrinsic). */
inline const ::rosa::spatial::FrameId kFrameChassisFrontStereoLeft = "chassis_front_stereo_left_optical_frame";
/** Chassis front stereo right (Camera2) optical frame (parent: chassis_front_stereo_left_optical_frame, source:
 * stereo-imu-chassis-front-intrinsic). */
inline const ::rosa::spatial::FrameId kFrameChassisFrontStereoRight = "chassis_front_stereo_right_optical_frame";
/** Chassis front stereo-coupled IMU frame (parent: chassis_front_stereo_left_optical_frame, source:
 * stereo-imu-chassis-front-intrinsic). */
inline const ::rosa::spatial::FrameId kFrameChassisFrontImu = "chassis_front_imu_frame";
/** Chassis rear stereo left (Camera1) optical frame (parent: base_link, source: stereo-chassis-rear-extrinsic). */
inline const ::rosa::spatial::FrameId kFrameChassisRearStereoLeft = "chassis_rear_stereo_left_optical_frame";
/** Chassis rear stereo right (Camera2) optical frame (parent: chassis_rear_stereo_left_optical_frame, source:
 * stereo-chassis-rear-intrinsic). */
inline const ::rosa::spatial::FrameId kFrameChassisRearStereoRight = "chassis_rear_stereo_right_optical_frame";
/** Chassis front 2D lidar sensor frame (parent: base_link, source: lidar-chassis-front). */
inline const ::rosa::spatial::FrameId kFrameChassisFrontLidar = "chassis_front_lidar_frame";

} // namespace cruzry1::geometry
