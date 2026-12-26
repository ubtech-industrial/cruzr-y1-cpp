#pragma once

#include <cruzry1/hardware/Joint.h>
#include <rosa/hardware/detail/JointGroupGatewayFactory.h>

#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace cruzry1::hardware {

inline ::std::vector<::std::string> jointIdsForGroup(const ::std::string& groupId) {
    const ::std::vector<::std::string> left{
        kJointLeftShoulderPitch, kJointLeftShoulderRoll, kJointLeftShoulderYaw, kJointLeftElbowRoll,
        kJointLeftElbowYaw,      kJointLeftWristRoll,    kJointLeftWristPitch,
    };
    const ::std::vector<::std::string> right{
        kJointRightShoulderPitch, kJointRightShoulderRoll, kJointRightShoulderYaw, kJointRightElbowRoll,
        kJointRightElbowYaw,      kJointRightWristRoll,    kJointRightWristPitch,
    };
    const ::std::vector<::std::string> torso{
        kJointTorsoLift,
    };
    if (groupId == kJointGroupLeftArm)
        return left;
    if (groupId == kJointGroupRightArm)
        return right;
    if (groupId == kJointGroupDualArms) {
        auto both = left;
        both.insert(both.end(), right.begin(), right.end());
        return both;
    }
    if (groupId == kJointGroupTorso)
        return torso;
    throw ::std::invalid_argument("unknown joint group: " + groupId);
}

} // namespace cruzry1::hardware

namespace rosa::context::detail {

template <>
struct EntityFactory<::rosa::hardware::JointGroupController> {
    static ::std::shared_ptr<::rosa::hardware::JointGroupController> create(const Context& context, ::std::string id,
                                                                            ServiceSelector selector) {
        auto ids = ::cruzry1::hardware::jointIdsForGroup(id);
        return ::rosa::hardware::detail::makeJointGroupGateway(context, ::std::move(id), ::std::move(ids),
                                                               ::std::move(selector));
    }
};

template <>
struct EntityFactory<::rosa::hardware::direct::JointGroupController> {
    static ::std::shared_ptr<::rosa::hardware::direct::JointGroupController> create(const Context& context,
                                                                                    ::std::string id,
                                                                                    ServiceSelector selector) {
        auto ids = ::cruzry1::hardware::jointIdsForGroup(id);
        return ::rosa::hardware::detail::makeDirectJointGroupGateway(context, ::std::move(id), ::std::move(ids),
                                                                     ::std::move(selector));
    }
};
} // namespace rosa::context::detail
