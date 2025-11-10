#include "Swerve.h"
#include "SwerveModule.h"

Swerve::Swerve() {
    // module locations
    frc::Translation2d flLoc = {WHEELBASE/2, TRACKWIDTH/2};
    frc::Translation2d frLoc = {WHEELBASE/2, -TRACKWIDTH/2};
    frc::Translation2d blLoc = {-WHEELBASE/2, TRACKWIDTH/2};
    frc::Translation2d brLoc = {-WHEELBASE/2, -TRACKWIDTH/2};
    wpi::array<frc::Translation2d, 4> moduleLocations = {flLoc, frLoc, blLoc, brLoc};
    // module positions
    frc::SwerveModulePosition flPos = {0_m, {0_tr}};
    frc::SwerveModulePosition frPos = {0_m, {0_tr}};
    frc::SwerveModulePosition blPos = {0_m, {0_tr}};
    frc::SwerveModulePosition brPos = {0_m, {0_tr}};
    wpi::array<frc::SwerveModulePosition, 4> modulePositions = {flPos, frPos, blPos, brPos};
    // pose estimators
    frc::Rotation2d gyro = {0_tr};
    frc::Pose2d initialPose = {0_m, 0_m, gyro};
    kinematics = new frc::SwerveDriveKinematics<4>(moduleLocations);
    poseEstimator = new frc::SwerveDrivePoseEstimator<4>(&kinematics, &gyro, &modulePositions, &initialPose);
    // modules
    fl = new SwerveModule({1, 1, 2, flLoc, FL_OFFSET});
    fr = new SwerveModule({2, 3, 4, frLoc, FL_OFFSET});
    bl = new SwerveModule({3, 5, 6, blLoc, FL_OFFSET});
    br = new SwerveModule({4, 7, 8, brLoc, FL_OFFSET});
}
