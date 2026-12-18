// Copyright 2026 Volodymyr Shkriabets (vshcryabets@gmail.com)
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#pragma once

#include <cstdint>
#include <future>
#include <memory>
#include <atomic>

#include "JkBmsFrames.h"
#include "CppWrappers.h"
#include "CFunctions.h"

#ifdef JKBMSCPP_USE_STATEFLOW
#include "stateflow.h"
#endif

namespace JkBmsCpp {
    constexpr static uint8_t DEVICE_INFO_REGISTER = ::DEVICE_INFO_REGISTER;
    constexpr static uint8_t CELLS_INFO_REGISTER = ::CELLS_INFO_REGISTER;

    typedef std::future<Expected<DeviceInfoResponse, ControllerError>> DeviceInfoFuture;
    typedef std::promise<Expected<DeviceInfoResponse, ControllerError>> DeviceInfoPromise;

    typedef std::future<CellInfoResponse> CellInfoFuture;
    typedef std::promise<CellInfoResponse> CellInfoPromise;

    class CellInfoStateListener {
    public:
        virtual ~CellInfoStateListener() = default;
        virtual void onCellInfoStateChanged(const CellInfoResponse& response) = 0;
    };

    class Source {
    public:
        virtual ~Source() = default;
        /** Connect to the source */
        virtual SourceError connect() = 0;
        /** Disconnect from the source */
        virtual SourceError disconnect() = 0;
        /** Send a command to the source */
        virtual SourceError sendCommand(
            const JkBmsDataBuffer command,
            const UuidStr service_uuid,
            const UuidStr char_uuid
        ) = 0;
        /** Subscribe to a characteristic */
        virtual SourceError subscribe(
            const UuidStr service_uuid,
            const UuidStr char_uuid,
            void* context,
            void(*callback)(void* context, const JkBmsDataBuffer data)
        ) = 0;
        /** Unsubscribe from a characteristic */
        virtual SourceError unsubscribe(
            const UuidStr service_uuid,
            const UuidStr char_uuid
        ) = 0;
        /** Get the MTU size of the source */
        virtual size_t getMtu() = 0;
    };

#ifdef JKBMSCPP_USE_STATEFLOW
    class Controller;

    class CellInfoSubscribeListener: public flow::SubscribeListener<CellInfo> {
        private:
            Controller &controller;
        public:
            CellInfoSubscribeListener(Controller &ctrl) : controller(ctrl) {}
            virtual ~CellInfoSubscribeListener() = default;
            void onSubscribe(flow::StateListener<CellInfo> *listener) override;
            void onUnsubscribe(flow::StateListener<CellInfo> *listener) override;
            void onFirstSubscribe() override;
            void onLastUnsubscribe() override;
    };
#endif

    class Controller
    {
    public:
        static UuidStr SERVICE_UUID;
        static UuidStr CHARACTERISTIC_UUID;
        constexpr static size_t MAX_PACKET_SIZE = 320;
        constexpr static size_t DEFAULT_PACKET_SIZE = 300;
    private:
        Source* source;
        Log& log;
        // TODO use JkBmsBuffer
        JkBmsByteBuffer responseBuffer;
        std::unique_ptr<DeviceInfoPromise> pendingDeviceInfoRequest;
        std::unique_ptr<CellInfoPromise> pendingCellInfoRequest;
        std::atomic<bool> cellInfoUpdatesRequested;
#ifdef JKBMSCPP_USE_STATEFLOW
        CellInfoSubscribeListener cellInfoSubscribeListener;
        std::shared_ptr<flow::StateFlowImpl<CellInfo>> cellInfoStateFlow;
#endif        

        static void notificationCallback(
            void* ctx,
           const JkBmsDataBuffer data);
        void handleResponse(const JkBmsDataBuffer data) noexcept;
        void handleDeviceInfoResponse(const JkBmsDataBuffer data) noexcept;
        void handleCellInfoResponse(const JkBmsDataBuffer data) noexcept;
    public:
        Controller(Log& logger = (Log&)dumpLogInstance);
        virtual void start(Source* source);
        virtual void end();
        ~Controller();
        virtual DeviceInfoFuture readDeviceState();
        virtual CellInfoFuture readCellsState();

        // Ask BMS to start cell info periodic updates
        ControllerError startCellInfoPeriodicUpdates() noexcept;
        ControllerError stopCellInfoPeriodicUpdates() noexcept;

#ifdef JKBMSCPP_USE_STATEFLOW
        virtual std::shared_ptr<flow::StateFlow<CellInfo>> observeCellInfoState();
#endif
    private:
        static DumpLog dumpLogInstance;

};

} // namespace JkBmsCpp