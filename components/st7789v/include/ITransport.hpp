#pragma once

#include <cstdint>
#include <tuple>
#include <span>
#include <functional>

namespace St7789v
{

    struct ITransmissionFrameConst
    {
        virtual constexpr ~ITransmissionFrameConst() = default;
        virtual uint8_t GetCommand() const = 0;
        virtual bool HasDelay() const = 0;
        virtual std::span<const uint8_t> GetData() const = 0;
    };

    struct TransmissionFrameConst : public ITransmissionFrameConst
    {
        const uint8_t command;
        bool delay;
        std::span<const uint8_t> data;

        constexpr TransmissionFrameConst(uint8_t command, std::span<const uint8_t> data) : command(command), data(data) {}

        uint8_t GetCommand() const override { return command; }

        bool HasDelay() const override { return false; }

        std::span<const uint8_t> GetData() const override { return data; }
    };

    template <uint8_t Cmd, bool Delay, uint8_t... Bytes>
    struct TransmissionFrameStatic final : public ITransmissionFrameConst {
        static constexpr std::array<uint8_t, sizeof...(Bytes)> storage = {Bytes...};

        uint8_t GetCommand() const override { return Cmd; }

        bool HasDelay() const override { return Delay; }

        std::span<const uint8_t> GetData() const override {
            return std::span<const uint8_t>(storage.data(), storage.size());
        }
    };

    // Store them in an array of reference_wrappers pointing to ITransmissionFrame
    template <class... Ts>
    inline constexpr auto MakeCommandSequence(Ts&&... frames)
    {
        return std::array<std::reference_wrapper<const ITransmissionFrameConst>, sizeof...(Ts)>{
            std::cref(frames)...
        };
    }

    class ITransport
    {
    public:
        virtual ~ITransport() = default;
        
        virtual void Write(const ITransmissionFrameConst& transmissionFrame) = 0;
        virtual void Read(const uint8_t command, std::span<uint8_t> data) = 0;

    };
} // namespace St7789v
