
#include "BitStream.h"
#include "defines.h"
#include "global.h"
#include "network.h"
#include "SbLib.h"

#include "BaseNetworkType.hpp"
#include "RAKNetNetwork.hpp"



#ifdef RAKNET_NETWORK

#define AT_Log(...) AT_Log_I("SBNetwork", __VA_ARGS__)

SBNetwork::SBNetwork(bool) : mState(SBNETWORK_IDLE), mType() {

    mNetwork = nullptr;

    mConnections.Add(RAKNET_TYPE_DIRECT_JOIN);
    mConnections.Add(RAKNET_TYPE_DIRECT_HOST);
    mConnections.Add(RAKNET_TYPE_NAT_JOIN);
    mConnections.Add(RAKNET_TYPE_NAT_HOST);

    AT_Log("Started SBNetwork");
}

SLONG SBNetwork::GetMessageCount() { return mNetwork->GetMessageCount(); }

bool SBNetwork::Connect(SBStr) {
    return false; // No longer used..
}

bool SBNetwork::Connect(SBStr, const char *ip) { return mNetwork->Connect(ip); }

void SBNetwork::DisConnect() {
    if (mNetwork != nullptr) {
        mNetwork->Disconnect();
        delete mNetwork;
        mNetwork = nullptr;
    }
}

bool SBNetwork::CreateSession(SBStr name, SBNetworkCreation *settings) { return mNetwork->CreateSession(settings); }

void SBNetwork::CloseSession() { mNetwork->CloseSession(); }

ULONG SBNetwork::GetLocalPlayerID() {
    if (mNetwork == nullptr) {
        return 0;
    }

    return mNetwork->GetLocalPlayerID();
}

SBProviderEnum SBNetwork::GetProviderID(char *name) {
    if (strcmp(name, RAKNET_TYPE_DIRECT_JOIN) == 0) {
        return SBProviderEnum::SBNETWORK_RAKNET_DIRECT_JOIN;
    }
    if (strcmp(name, RAKNET_TYPE_DIRECT_HOST) == 0) {
        return SBProviderEnum::SBNETWORK_RAKNET_DIRECT_HOST;
    }
    if (strcmp(name, RAKNET_TYPE_NAT_JOIN) == 0) {
        return SBProviderEnum::SBNETWORK_RAKNET_NAT_JOIN;
    }
    if (strcmp(name, RAKNET_TYPE_NAT_HOST) == 0) {
        return SBProviderEnum::SBNETWORK_RAKNET_NAT_HOST;
    }
    return SBProviderEnum::SBNETWORK_NONE;
}

SBProviderEnum SBNetwork::GetSelectedProviderID() const { return mType; }

SBCapabilitiesFlags SBNetwork::GetSelectedProviderCapabilities() const {
    if (mNetwork)
        return mNetwork->GetCapabilities();

    return SBCapabilitiesFlags::SBNETWORK_NONE;
}

void SBNetwork::SetProvider(SBProviderEnum type) {
    mType = type;
    switch (type) {

    case SBProviderEnum::SBNETWORK_RAKNET_DIRECT_JOIN:
    case SBProviderEnum::SBNETWORK_RAKNET_DIRECT_HOST:
    case SBProviderEnum::SBNETWORK_RAKNET_NAT_HOST:
    case SBProviderEnum::SBNETWORK_RAKNET_NAT_JOIN: {
        RAKNetNetwork *const net = new RAKNetNetwork;
        net->SetNatMode(type >= SBProviderEnum::SBNETWORK_RAKNET_NAT_JOIN);

        mNetwork = net;
        break;
    }
    case SBProviderEnum::SBNETWORK_NONE:
        TeakLibW_Exception(FNL, ExcNever);
        break;
    }

    mNetwork->Initialize();
}

bool SBNetwork::IsEnumSessionFinished() const { return mNetwork->IsSessionFinished(); }

bool SBNetwork::IsInSession() const { return mNetwork->IsInSession(); }

bool SBNetwork::IsInitialized() const { return mNetwork != nullptr; }

bool SBNetwork::Send(BUFFER<UBYTE> &buffer, ULONG length, ULONG peerId, bool compress) { return mNetwork->Send(buffer, length, peerId, compress); }

bool SBNetwork::Receive(UBYTE **buffer, ULONG &size) { return mNetwork->Receive(buffer, size); }

SBList<SBNetworkPlayer *> *SBNetwork::GetAllPlayers() { return mNetwork->GetAllPlayers(); }

bool SBNetwork::JoinSession(const SBStr &name, SBStr user) {
    if (mNetwork->IsServerSearchable()) {
        return mNetwork->GetServerSearcher()->JoinSession(name, user);
    }

    return false;
}

SBList<std::shared_ptr<SBStr>> *SBNetwork::GetSessionListAsync() {
    if (mNetwork->IsServerSearchable()) {
        return mNetwork->GetServerSearcher()->GetSessionListAsync();
    }

    return nullptr;
}

bool SBNetwork::StartGetSessionListAsync() {
    if (mNetwork->IsServerSearchable()) {
        return mNetwork->GetServerSearcher()->StartGetSessionListAsync();
    }

    return false;
}

SBList<SBStr> *SBNetwork::GetConnectionList() { return &mConnections; }

void SBNetwork::SetMasterServer(const SBStr &masterServer) {
    if (mNetwork->IsServerSearchable()) {
        mNetwork->GetServerSearcher()->SetMasterServer(masterServer, 61013);
    }
}
#endif
