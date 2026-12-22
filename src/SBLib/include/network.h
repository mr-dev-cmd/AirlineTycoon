#pragma once

#define RAKNET_NETWORK

#include "BaseNetworkType.hpp"
#include "SbLib.h"

#include <memory>


#ifdef RAKNET_NETWORK

enum SBMultiplayerStateEnum {
    SBNETWORK_SEARCHING,
    SBNETWORK_PLAYING,
    SBNETWORK_IDLE,
};

class SBNetwork {
  public:
    SBNetwork(bool);

    SLONG GetMessageCount();
    bool Connect(SBStr);
    bool Connect(SBStr, const char *);
    void DisConnect();
    bool CreateSession(SBStr, SBNetworkCreation *);
    void CloseSession();
    ULONG GetLocalPlayerID();
    SBList<SBStr> *GetConnectionList();
    SBList<std::shared_ptr<SBStr>> *GetSessionListAsync();
    bool StartGetSessionListAsync();
    void SetMasterServer(const SBStr &masterServer);
    static SBProviderEnum GetProviderID(char *);
    SBProviderEnum GetSelectedProviderID() const;
    SBCapabilitiesFlags GetSelectedProviderCapabilities() const;
    void SetProvider(SBProviderEnum);
    bool IsEnumSessionFinished() const;
    bool IsInSession() const;
    bool IsInitialized() const;
    bool Send(BUFFER<UBYTE> &, ULONG, ULONG, bool);
    bool Receive(UBYTE **, ULONG &);
    bool JoinSession(const SBStr &, SBStr);
    SBList<SBNetworkPlayer *> *GetAllPlayers();

  private:
    SBList<SBStr> mConnections;

    SBMultiplayerStateEnum mState;

    BaseNetworkType *mNetwork;
    SBProviderEnum mType;
};

#endif
