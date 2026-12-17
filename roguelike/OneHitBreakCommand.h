#pragma once

#include "BlockHitCommand.h"

class OneHitBreakCommand final : public BlockHitCommand {
public:
    void execute(BlockHitReceiver& receiver) const override;
};
