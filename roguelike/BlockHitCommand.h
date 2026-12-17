#pragma once

// Receiver in the Command pattern: block classes expose their hit state here.
class BlockHitReceiver {
public:
    virtual ~BlockHitReceiver() = default;
    virtual int& commandHitCount() = 0;
    virtual int commandHitPoints() const = 0;
};

// Command interface used by the ball when it hits a block.
class BlockHitCommand {
public:
    virtual ~BlockHitCommand() = default;
    virtual void execute(BlockHitReceiver& receiver) const = 0;
};

// Default command: register one normal hit.
class RegisterBlockHitCommand final : public BlockHitCommand {
public:
    void execute(BlockHitReceiver& receiver) const override;
};
