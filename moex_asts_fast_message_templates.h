// GENERATED FILE. DO NOT EDIT.
#pragma once
#include "fast_decoder.h" // Или путь к вашему main.cpp / fast_decoder.h

namespace Generated {
    using namespace fast::meta;

    // Template: A (ID: 2101)
    using Meta_A = MessageTemplate<2101,
        String<"MessageType", Operator::Constant, false>,
        String<"BeginString", Operator::Constant, false>,
        String<"SenderCompID", Operator::Constant, false>,
        String<"TargetCompID", Operator::None, false>,
        UInt32<"MsgSeqNum", Operator::None, false>,
        UInt64<"SendingTime", Operator::None, false>,
        Int32<"HeartBtInt", Operator::None, false>,
        String<"Username", Operator::None, true>,
        String<"Password", Operator::None, true>,
        String<"DefaultApplVerID", Operator::None, false>
    >;

    // Template: 5 (ID: 2102)
    using Meta_5 = MessageTemplate<2102,
        String<"MessageType", Operator::Constant, false>,
        String<"BeginString", Operator::Constant, false>,
        String<"SenderCompID", Operator::Constant, false>,
        String<"TargetCompID", Operator::None, false>,
        UInt32<"MsgSeqNum", Operator::None, false>,
        UInt64<"SendingTime", Operator::None, false>,
        String<"Text", Operator::None, true>
    >;

    // Template: W_Generic (ID: 2803)
    using Meta_W_Generic = MessageTemplate<2803,
        String<"MessageType", Operator::Constant, false>,
        String<"BeginString", Operator::Constant, false>,
        String<"ApplVerID", Operator::Constant, false>,
        String<"SenderCompID", Operator::Constant, false>,
        UInt32<"MsgSeqNum", Operator::None, false>,
        UInt64<"SendingTime", Operator::None, false>,
        String<"TradingSessionID", Operator::None, true>,
        String<"Symbol", Operator::None, false>,
        UInt32<"LastMsgSeqNumProcessed", Operator::None, true>,
        Int32<"RptSeq", Operator::None, false>,
        UInt32<"LastFragment", Operator::None, true>,
        UInt32<"RouteFirst", Operator::None, true>,
        Int32<"TradSesStatus", Operator::None, true>,
        Int32<"MDSecurityTradingStatus", Operator::None, true>,
        UInt32<"AuctionIndicator", Operator::None, true>,
        Decimal<"NetChgPrevDay", Operator::None, Operator::None, Operator::None, true>,
        Decimal<"PriceImprovement", Operator::None, Operator::None, Operator::None, true>,
        Sequence<
            UInt32<"NoMDEntries">,
            String<"MDEntryType", Operator::None, true>,
            String<"MDEntryID", Operator::None, true>,
            UInt32<"MDEntryDate", Operator::None, true>,
            UInt32<"MDEntryTime", Operator::None, true>,
            UInt32<"OrigTime", Operator::None, true>,
            Decimal<"MDEntryPx", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"MDEntrySize", Operator::None, Operator::None, Operator::None, true>,
            String<"QuoteCondition", Operator::None, true>,
            String<"TradeCondition", Operator::None, true>,
            String<"OpenCloseSettlFlag", Operator::None, true>,
            String<"OrdType", Operator::None, true>,
            UInt32<"EffectiveTime", Operator::None, true>,
            UInt32<"StartTime", Operator::None, true>,
            Decimal<"AccruedInterestAmt", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"ChgFromWAPrice", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"ChgOpenInterest", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"BidMarketSize", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"AskMarketSize", Operator::None, Operator::None, Operator::None, true>,
            Int32<"TotalNumOfTrades", Operator::None, true>,
            Decimal<"TradeValue", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"Yield", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"TotalVolume", Operator::None, Operator::None, Operator::None, true>,
            Int32<"OfferNbOr", Operator::None, true>,
            Int32<"BidNbOr", Operator::None, true>,
            Decimal<"ChgFromSettlmnt", Operator::None, Operator::None, Operator::None, true>,
            UInt32<"SettlDate", Operator::None, true>,
            UInt32<"SettlDate2", Operator::None, true>,
            String<"SettleType", Operator::None, true>,
            Int32<"SumQtyOfBest", Operator::None, true>,
            String<"OrderSide", Operator::None, true>,
            String<"OrderStatus", Operator::None, true>,
            Decimal<"MinCurrPx", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"IndexCrossRate", Operator::None, Operator::None, Operator::None, true>,
            UInt32<"MinCurrPxChgTime", Operator::None, true>,
            String<"TradingSession", Operator::None, true>,
            UInt32<"SecurityStatistics", Operator::None, true>,
            UInt32<"VolumeIndicator", Operator::None, true>,
            Decimal<"Price", Operator::None, Operator::None, Operator::None, true>,
            Int32<"PriceType", Operator::None, true>,
            Decimal<"NominalValue", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"RepoToPx", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"BuyBackPx", Operator::None, Operator::None, Operator::None, true>,
            UInt32<"BuyBackDate", Operator::None, true>,
            UInt32<"CXFlag", Operator::None, true>,
            String<"TradingSessionSubID", Operator::None, true>,
            Decimal<"PMLUpperLimit", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"PMLLowerLimit", Operator::None, Operator::None, Operator::None, true>>
    >;

    // Template: X_Generic (ID: 2704)
    using Meta_X_Generic = MessageTemplate<2704,
        String<"MessageType", Operator::Constant, false>,
        String<"ApplVerID", Operator::Constant, false>,
        String<"BeginString", Operator::Constant, false>,
        String<"SenderCompID", Operator::Constant, false>,
        UInt32<"MsgSeqNum", Operator::None, false>,
        UInt64<"SendingTime", Operator::None, false>,
        Sequence<
            UInt32<"NoMDEntries">,
            UInt32<"MDUpdateAction", Operator::None, true>,
            String<"MDEntryType", Operator::None, true>,
            String<"MDEntryID", Operator::None, true>,
            Int32<"RptSeq", Operator::None, true>,
            UInt32<"MDEntryDate", Operator::None, true>,
            UInt32<"OrigTime", Operator::None, true>,
            UInt32<"SettlDate", Operator::None, true>,
            UInt32<"SettlDate2", Operator::None, true>,
            String<"SettleType", Operator::None, true>,
            UInt32<"MDEntryTime", Operator::None, true>,
            UInt32<"EffectiveTime", Operator::None, true>,
            UInt32<"StartTime", Operator::None, true>,
            String<"Symbol", Operator::None, true>,
            Decimal<"MDEntryPx", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"MDEntrySize", Operator::None, Operator::None, Operator::None, true>,
            String<"QuoteCondition", Operator::None, true>,
            String<"TradeCondition", Operator::None, true>,
            String<"OpenCloseSettlFlag", Operator::None, true>,
            String<"OrdType", Operator::None, true>,
            Decimal<"NetChgPrevDay", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"PriceImprovement", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"AccruedInterestAmt", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"ChgFromWAPrice", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"ChgOpenInterest", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"BidMarketSize", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"AskMarketSize", Operator::None, Operator::None, Operator::None, true>,
            Int32<"TotalNumOfTrades", Operator::None, true>,
            Decimal<"TradeValue", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"Yield", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"TotalVolume", Operator::None, Operator::None, Operator::None, true>,
            Int32<"OfferNbOr", Operator::None, true>,
            Int32<"BidNbOr", Operator::None, true>,
            Decimal<"ChgFromSettlmnt", Operator::None, Operator::None, Operator::None, true>,
            Int32<"SumQtyOfBest", Operator::None, true>,
            String<"OrderSide", Operator::None, true>,
            String<"OrderStatus", Operator::None, true>,
            Decimal<"MinCurrPx", Operator::None, Operator::None, Operator::None, true>,
            UInt32<"MinCurrPxChgTime", Operator::None, true>,
            Decimal<"IndexCrossRate", Operator::None, Operator::None, Operator::None, true>,
            String<"TradingSession", Operator::None, true>,
            UInt32<"SecurityStatistics", Operator::None, true>,
            UInt32<"VolumeIndicator", Operator::None, true>,
            Decimal<"Price", Operator::None, Operator::None, Operator::None, true>,
            Int32<"PriceType", Operator::None, true>,
            Decimal<"NominalValue", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"RepoToPx", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"BuyBackPx", Operator::None, Operator::None, Operator::None, true>,
            UInt32<"BuyBackDate", Operator::None, true>,
            UInt32<"CXFlag", Operator::None, true>,
            UInt32<"RepoTerm", Operator::Copy, true>,
            String<"TradingSessionID", Operator::None, true>,
            String<"TradingSessionSubID", Operator::None, true>>
    >;

    // Template: W_OLS_FOND (ID: 2910)
    using Meta_W_OLS_FOND = MessageTemplate<2910,
        String<"MessageType", Operator::Constant, false>,
        String<"BeginString", Operator::Constant, false>,
        String<"ApplVerID", Operator::Constant, false>,
        String<"SenderCompID", Operator::Constant, false>,
        UInt32<"MsgSeqNum", Operator::None, false>,
        UInt64<"SendingTime", Operator::None, false>,
        UInt32<"LastMsgSeqNumProcessed", Operator::None, true>,
        Int32<"RptSeq", Operator::None, false>,
        UInt32<"LastFragment", Operator::None, true>,
        UInt32<"RouteFirst", Operator::None, true>,
        Int32<"TradSesStatus", Operator::None, true>,
        String<"TradingSessionID", Operator::None, true>,
        String<"Symbol", Operator::None, false>,
        Int32<"MDSecurityTradingStatus", Operator::None, true>,
        UInt32<"AuctionIndicator", Operator::None, true>,
        Sequence<
            UInt32<"NoMDEntries">,
            String<"MDEntryType", Operator::Copy, true>,
            String<"MDEntryID", Operator::None, true>,
            UInt32<"MDEntryDate", Operator::Copy, true>,
            UInt32<"MDEntryTime", Operator::Copy, true>,
            UInt32<"OrigTime", Operator::Copy, true>,
            Decimal<"MDEntryPx", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            Decimal<"MDEntrySize", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            Decimal<"Yield", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            String<"OrderStatus", Operator::Copy, true>,
            String<"OrdType", Operator::Copy, true>,
            Decimal<"TotalVolume", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            String<"TradingSession", Operator::None, true>,
            UInt32<"SecurityStatistics", Operator::None, true>,
            String<"LiquidityType", Operator::None, true>,
            String<"TradingSessionSubID", Operator::Copy, true>,
            UInt32<"TradeSessionDate", Operator::Copy, true>>
    >;

    // Template: W_OLS_CURR (ID: 3700)
    using Meta_W_OLS_CURR = MessageTemplate<3700,
        String<"MessageType", Operator::Constant, false>,
        String<"BeginString", Operator::Constant, false>,
        String<"ApplVerID", Operator::Constant, false>,
        String<"SenderCompID", Operator::Constant, false>,
        UInt32<"MsgSeqNum", Operator::None, false>,
        UInt64<"SendingTime", Operator::None, false>,
        UInt32<"LastMsgSeqNumProcessed", Operator::None, true>,
        Int32<"RptSeq", Operator::None, false>,
        UInt32<"LastFragment", Operator::None, true>,
        UInt32<"RouteFirst", Operator::None, true>,
        Int32<"TradSesStatus", Operator::None, true>,
        String<"TradingSessionID", Operator::None, true>,
        String<"Symbol", Operator::None, false>,
        Int32<"MDSecurityTradingStatus", Operator::None, true>,
        Sequence<
            UInt32<"NoMDEntries">,
            String<"MDEntryType", Operator::Copy, true>,
            String<"MDEntryID", Operator::None, true>,
            UInt32<"MDEntryDate", Operator::Copy, true>,
            UInt32<"MDEntryTime", Operator::Copy, true>,
            UInt32<"OrigTime", Operator::Copy, true>,
            Decimal<"MDEntryPx", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            Decimal<"MDEntrySize", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            String<"OrderStatus", Operator::Copy, true>,
            String<"TradingSession", Operator::None, true>,
            UInt32<"SecurityStatistics", Operator::None, true>,
            String<"TradingSessionSubID", Operator::Copy, true>>
    >;

    // Template: W_TLS_FOND (ID: 2811)
    using Meta_W_TLS_FOND = MessageTemplate<2811,
        String<"MessageType", Operator::Constant, false>,
        String<"BeginString", Operator::Constant, false>,
        String<"ApplVerID", Operator::Constant, false>,
        String<"SenderCompID", Operator::Constant, false>,
        UInt32<"MsgSeqNum", Operator::None, false>,
        UInt64<"SendingTime", Operator::None, false>,
        UInt32<"LastMsgSeqNumProcessed", Operator::None, true>,
        Int32<"RptSeq", Operator::None, false>,
        UInt32<"LastFragment", Operator::None, true>,
        UInt32<"RouteFirst", Operator::None, true>,
        Int32<"TradSesStatus", Operator::None, true>,
        String<"TradingSessionID", Operator::None, true>,
        String<"Symbol", Operator::None, false>,
        Int32<"MDSecurityTradingStatus", Operator::None, true>,
        UInt32<"AuctionIndicator", Operator::None, true>,
        Sequence<
            UInt32<"NoMDEntries">,
            String<"MDEntryType", Operator::None, false>,
            String<"MDEntryID", Operator::None, true>,
            UInt32<"MDEntryDate", Operator::Copy, true>,
            UInt32<"MDEntryTime", Operator::Copy, true>,
            UInt32<"OrigTime", Operator::Copy, true>,
            String<"OrderSide", Operator::Copy, true>,
            Decimal<"MDEntryPx", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            Decimal<"MDEntrySize", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            Decimal<"AccruedInterestAmt", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            Decimal<"TradeValue", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            Decimal<"Yield", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            UInt32<"SettlDate", Operator::Copy, true>,
            String<"SettleType", Operator::Copy, true>,
            Decimal<"Price", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            Int32<"PriceType", Operator::Copy, true>,
            Decimal<"RepoToPx", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            Decimal<"BuyBackPx", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            UInt32<"BuyBackDate", Operator::Copy, true>,
            Decimal<"TotalVolume", Operator::None, Operator::None, Operator::None, true>,
            UInt32<"RepoTerm", Operator::Copy, true>,
            String<"TradingSession", Operator::None, true>,
            UInt32<"SecurityStatistics", Operator::None, true>,
            String<"TradingSessionSubID", Operator::Copy, true>,
            String<"RefOrderID", Operator::Copy, true>,
            UInt32<"TradeSessionDate", Operator::Copy, true>>
    >;

    // Template: W_TLS_CURR (ID: 3701)
    using Meta_W_TLS_CURR = MessageTemplate<3701,
        String<"MessageType", Operator::Constant, false>,
        String<"BeginString", Operator::Constant, false>,
        String<"ApplVerID", Operator::Constant, false>,
        String<"SenderCompID", Operator::Constant, false>,
        UInt32<"MsgSeqNum", Operator::None, false>,
        UInt64<"SendingTime", Operator::None, false>,
        UInt32<"LastMsgSeqNumProcessed", Operator::None, true>,
        Int32<"RptSeq", Operator::None, false>,
        UInt32<"LastFragment", Operator::None, true>,
        UInt32<"RouteFirst", Operator::None, true>,
        Int32<"TradSesStatus", Operator::None, true>,
        String<"TradingSessionID", Operator::None, true>,
        String<"Symbol", Operator::None, false>,
        Int32<"MDSecurityTradingStatus", Operator::None, true>,
        Sequence<
            UInt32<"NoMDEntries">,
            String<"MDEntryType", Operator::None, false>,
            String<"MDEntryID", Operator::None, true>,
            UInt32<"MDEntryDate", Operator::Copy, true>,
            UInt32<"MDEntryTime", Operator::Copy, true>,
            UInt32<"OrigTime", Operator::Copy, true>,
            String<"OrderSide", Operator::Copy, true>,
            Decimal<"MDEntryPx", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            Decimal<"MDEntrySize", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            Decimal<"TradeValue", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            UInt32<"SettlDate", Operator::Copy, true>,
            String<"SettleType", Operator::Copy, true>,
            Decimal<"Price", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            Int32<"PriceType", Operator::Copy, true>,
            Decimal<"RepoToPx", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            Decimal<"BuyBackPx", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            UInt32<"BuyBackDate", Operator::Copy, true>,
            String<"TradingSession", Operator::None, true>,
            UInt32<"SecurityStatistics", Operator::None, true>,
            String<"TradingSessionSubID", Operator::Copy, true>,
            String<"RefOrderID", Operator::Copy, true>>
    >;

    // Template: X_MSR_FOND (ID: 2823)
    using Meta_X_MSR_FOND = MessageTemplate<2823,
        String<"MessageType", Operator::Constant, false>,
        String<"ApplVerID", Operator::Constant, false>,
        String<"BeginString", Operator::Constant, false>,
        String<"SenderCompID", Operator::Constant, false>,
        UInt32<"MsgSeqNum", Operator::None, false>,
        UInt64<"SendingTime", Operator::None, false>,
        UInt64<"LastUpdateTime", Operator::None, true>,
        Sequence<
            UInt32<"NoMDEntries">,
            UInt32<"MDUpdateAction", Operator::None, true>,
            String<"MDEntryType", Operator::None, true>,
            String<"MDEntryID", Operator::None, true>,
            String<"Symbol", Operator::None, true>,
            Int32<"RptSeq", Operator::None, true>,
            Int32<"TotalNumOfTrades", Operator::None, true>,
            Decimal<"TradeValue", Operator::None, Operator::None, Operator::None, true>,
            Int32<"OfferNbOr", Operator::None, true>,
            Int32<"BidNbOr", Operator::None, true>,
            Decimal<"MDEntryPx", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"MDEntrySize", Operator::None, Operator::None, Operator::None, true>,
            UInt32<"MDEntryDate", Operator::None, true>,
            UInt32<"MDEntryTime", Operator::None, true>,
            UInt32<"StartTime", Operator::None, true>,
            String<"QuoteCondition", Operator::None, true>,
            String<"TradeCondition", Operator::None, true>,
            String<"OpenCloseSettlFlag", Operator::None, true>,
            Decimal<"NetChgPrevDay", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"PriceImprovement", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"AccruedInterestAmt", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"ChgFromWAPrice", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"ChgOpenInterest", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"BidMarketSize", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"AskMarketSize", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"Yield", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"ChgFromSettlmnt", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"MinCurrPx", Operator::None, Operator::None, Operator::None, true>,
            UInt32<"MinCurrPxChgTime", Operator::None, true>,
            Decimal<"IndexCrossRate", Operator::None, Operator::None, Operator::None, true>,
            String<"TradingSession", Operator::None, true>,
            UInt32<"SecurityStatistics", Operator::None, true>,
            UInt32<"VolumeIndicator", Operator::None, true>,
            UInt32<"SettlDate", Operator::None, true>,
            UInt32<"SettlDate2", Operator::None, true>,
            String<"SettleType", Operator::None, true>,
            UInt32<"CXFlag", Operator::None, true>,
            String<"TradingSessionID", Operator::None, true>,
            String<"TradingSessionSubID", Operator::None, true>,
            Decimal<"PMLUpperLimit", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"PMLLowerLimit", Operator::None, Operator::None, Operator::None, true>>
    >;

    // Template: X_MSR_CURR (ID: 3813)
    using Meta_X_MSR_CURR = MessageTemplate<3813,
        String<"MessageType", Operator::Constant, false>,
        String<"ApplVerID", Operator::Constant, false>,
        String<"BeginString", Operator::Constant, false>,
        String<"SenderCompID", Operator::Constant, false>,
        UInt32<"MsgSeqNum", Operator::None, false>,
        UInt64<"SendingTime", Operator::None, false>,
        UInt64<"LastUpdateTime", Operator::None, true>,
        Sequence<
            UInt32<"NoMDEntries">,
            UInt32<"MDUpdateAction", Operator::None, true>,
            String<"MDEntryType", Operator::None, true>,
            String<"MDEntryID", Operator::None, true>,
            String<"Symbol", Operator::None, true>,
            Int32<"RptSeq", Operator::None, true>,
            Int32<"TotalNumOfTrades", Operator::None, true>,
            Decimal<"TradeValue", Operator::None, Operator::None, Operator::None, true>,
            Int32<"OfferNbOr", Operator::None, true>,
            Int32<"BidNbOr", Operator::None, true>,
            Decimal<"MDEntryPx", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"MDEntrySize", Operator::None, Operator::None, Operator::None, true>,
            UInt32<"MDEntryDate", Operator::None, true>,
            UInt32<"MDEntryTime", Operator::None, true>,
            UInt32<"StartTime", Operator::None, true>,
            String<"QuoteCondition", Operator::None, true>,
            String<"TradeCondition", Operator::None, true>,
            String<"OpenCloseSettlFlag", Operator::None, true>,
            Decimal<"NetChgPrevDay", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"ChgFromWAPrice", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"ChgOpenInterest", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"BidMarketSize", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"AskMarketSize", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"ChgFromSettlmnt", Operator::None, Operator::None, Operator::None, true>,
            UInt32<"SettlDate", Operator::None, true>,
            UInt32<"SettlDate2", Operator::None, true>,
            String<"SettleType", Operator::None, true>,
            UInt32<"CXFlag", Operator::None, true>,
            String<"TradingSessionID", Operator::None, true>,
            String<"TradingSessionSubID", Operator::None, true>,
            String<"TradingSession", Operator::None, true>,
            UInt32<"SecurityStatistics", Operator::None, true>,
            Decimal<"PMLUpperLimit", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"PMLLowerLimit", Operator::None, Operator::None, Operator::None, true>>
    >;

    // Template: X_OLR_FOND (ID: 2920)
    using Meta_X_OLR_FOND = MessageTemplate<2920,
        String<"MessageType", Operator::Constant, false>,
        String<"ApplVerID", Operator::Constant, false>,
        String<"BeginString", Operator::Constant, false>,
        String<"SenderCompID", Operator::Constant, false>,
        UInt32<"MsgSeqNum", Operator::None, false>,
        UInt64<"SendingTime", Operator::None, false>,
        Sequence<
            UInt32<"NoMDEntries">,
            UInt32<"MDUpdateAction", Operator::None, true>,
            String<"MDEntryType", Operator::Copy, true>,
            String<"MDEntryID", Operator::None, true>,
            String<"Symbol", Operator::Copy, true>,
            Int32<"RptSeq", Operator::None, true>,
            Decimal<"MDEntryPx", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            Decimal<"MDEntrySize", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            UInt32<"MDEntryDate", Operator::Copy, true>,
            UInt32<"MDEntryTime", Operator::Copy, true>,
            UInt32<"OrigTime", Operator::Copy, true>,
            Decimal<"Yield", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            String<"OrderStatus", Operator::Copy, true>,
            String<"OrdType", Operator::Copy, true>,
            Decimal<"TotalVolume", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            String<"TradingSession", Operator::Copy, true>,
            UInt32<"SecurityStatistics", Operator::Copy, true>,
            String<"LiquidityType", Operator::None, true>,
            String<"TradingSessionID", Operator::Copy, true>,
            String<"TradingSessionSubID", Operator::Copy, true>,
            UInt32<"TradeSessionDate", Operator::None, true>>
    >;

    // Template: X_OLR_CURR (ID: 3710)
    using Meta_X_OLR_CURR = MessageTemplate<3710,
        String<"MessageType", Operator::Constant, false>,
        String<"ApplVerID", Operator::Constant, false>,
        String<"BeginString", Operator::Constant, false>,
        String<"SenderCompID", Operator::Constant, false>,
        UInt32<"MsgSeqNum", Operator::None, false>,
        UInt64<"SendingTime", Operator::None, false>,
        Sequence<
            UInt32<"NoMDEntries">,
            UInt32<"MDUpdateAction", Operator::Copy, true>,
            String<"MDEntryType", Operator::Copy, true>,
            String<"MDEntryID", Operator::None, true>,
            String<"Symbol", Operator::Copy, true>,
            Int32<"RptSeq", Operator::None, true>,
            Decimal<"MDEntryPx", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            Decimal<"MDEntrySize", Operator::Copy, Operator::Copy, Operator::Copy, true>,
            UInt32<"MDEntryDate", Operator::Copy, true>,
            UInt32<"MDEntryTime", Operator::Copy, true>,
            UInt32<"OrigTime", Operator::Copy, true>,
            String<"OrderStatus", Operator::Copy, true>,
            String<"TradingSessionID", Operator::Copy, true>,
            String<"TradingSessionSubID", Operator::Copy, true>,
            String<"TradingSession", Operator::Copy, true>,
            UInt32<"SecurityStatistics", Operator::Copy, true>>
    >;

    // Template: X_TLR_FOND (ID: 2821)
    using Meta_X_TLR_FOND = MessageTemplate<2821,
        String<"MessageType", Operator::Constant, false>,
        String<"ApplVerID", Operator::Constant, false>,
        String<"BeginString", Operator::Constant, false>,
        String<"SenderCompID", Operator::Constant, false>,
        UInt32<"MsgSeqNum", Operator::None, false>,
        UInt64<"SendingTime", Operator::None, false>,
        Sequence<
            UInt32<"NoMDEntries">,
            UInt32<"MDUpdateAction", Operator::None, true>,
            String<"MDEntryType", Operator::None, false>,
            String<"MDEntryID", Operator::None, true>,
            String<"Symbol", Operator::None, true>,
            Int32<"RptSeq", Operator::None, true>,
            String<"OrderSide", Operator::None, true>,
            Decimal<"MDEntryPx", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"MDEntrySize", Operator::None, Operator::None, Operator::None, true>,
            String<"RefOrderID", Operator::None, true>,
            UInt32<"MDEntryDate", Operator::None, true>,
            UInt32<"MDEntryTime", Operator::None, true>,
            UInt32<"OrigTime", Operator::None, true>,
            Decimal<"AccruedInterestAmt", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"TradeValue", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"Yield", Operator::None, Operator::None, Operator::None, true>,
            UInt32<"SettlDate", Operator::None, true>,
            String<"SettleType", Operator::None, true>,
            Decimal<"Price", Operator::None, Operator::None, Operator::None, true>,
            Int32<"PriceType", Operator::None, true>,
            Decimal<"RepoToPx", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"BuyBackPx", Operator::None, Operator::None, Operator::None, true>,
            UInt32<"BuyBackDate", Operator::None, true>,
            UInt32<"RepoTerm", Operator::Copy, true>,
            Decimal<"TotalVolume", Operator::None, Operator::None, Operator::None, true>,
            String<"TradingSession", Operator::None, true>,
            UInt32<"SecurityStatistics", Operator::None, true>,
            String<"TradingSessionID", Operator::None, true>,
            String<"TradingSessionSubID", Operator::None, true>,
            UInt32<"TradeSessionDate", Operator::None, true>>
    >;

    // Template: X_TLR_CURR (ID: 3711)
    using Meta_X_TLR_CURR = MessageTemplate<3711,
        String<"MessageType", Operator::Constant, false>,
        String<"ApplVerID", Operator::Constant, false>,
        String<"BeginString", Operator::Constant, false>,
        String<"SenderCompID", Operator::Constant, false>,
        UInt32<"MsgSeqNum", Operator::None, false>,
        UInt64<"SendingTime", Operator::None, false>,
        Sequence<
            UInt32<"NoMDEntries">,
            UInt32<"MDUpdateAction", Operator::None, true>,
            String<"MDEntryType", Operator::None, false>,
            String<"MDEntryID", Operator::None, true>,
            String<"Symbol", Operator::None, true>,
            Int32<"RptSeq", Operator::None, true>,
            String<"OrderSide", Operator::None, true>,
            Decimal<"MDEntryPx", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"MDEntrySize", Operator::None, Operator::None, Operator::None, true>,
            String<"RefOrderID", Operator::None, true>,
            UInt32<"MDEntryDate", Operator::None, true>,
            UInt32<"MDEntryTime", Operator::None, true>,
            UInt32<"OrigTime", Operator::None, true>,
            Decimal<"TradeValue", Operator::None, Operator::None, Operator::None, true>,
            UInt32<"SettlDate", Operator::None, true>,
            String<"SettleType", Operator::None, true>,
            Decimal<"Price", Operator::None, Operator::None, Operator::None, true>,
            Int32<"PriceType", Operator::None, true>,
            Decimal<"RepoToPx", Operator::None, Operator::None, Operator::None, true>,
            Decimal<"BuyBackPx", Operator::None, Operator::None, Operator::None, true>,
            UInt32<"BuyBackDate", Operator::None, true>,
            String<"TradingSessionID", Operator::None, true>,
            String<"TradingSessionSubID", Operator::None, true>,
            String<"TradingSession", Operator::None, true>,
            UInt32<"SecurityStatistics", Operator::None, true>>
    >;

    // Template: d (ID: 2915)
    using Meta_d = MessageTemplate<2915,
        String<"MessageType", Operator::Constant, false>,
        String<"ApplVerID", Operator::Constant, false>,
        String<"BeginString", Operator::Constant, false>,
        String<"SenderCompID", Operator::Constant, false>,
        UInt32<"MsgSeqNum", Operator::Increment, false>,
        UInt64<"SendingTime", Operator::None, false>,
        String<"MessageEncoding", Operator::Default, false>,
        Int32<"TotNumReports", Operator::None, true>,
        String<"Symbol", Operator::None, true>,
        ByteVector<"SecurityID", Operator::None, true>,
        ByteVector<"SecurityIDSource", Operator::None, true>,
        Int32<"Product", Operator::None, true>,
        UInt32<"EveningSession", Operator::None, true>,
        UInt32<"MorningSession", Operator::None, true>,
        UInt32<"WeekendSession", Operator::None, true>,
        String<"QualifiedInvestor", Operator::None, true>,
        Int64<"ComplexProduct", Operator::None, true>,
        ByteVector<"Asset", Operator::None, true>,
        UInt32<"Subordbond", Operator::None, true>,
        ByteVector<"GcPoolId", Operator::None, true>,
        UInt32<"HighRisk", Operator::None, true>,
        UInt32<"CouponStartDate", Operator::None, true>,
        ByteVector<"CFICode", Operator::None, true>,
        ByteVector<"SecurityType", Operator::None, true>,
        UInt32<"MaturityDate", Operator::None, true>,
        UInt32<"SettlDate", Operator::None, true>,
        String<"SettleType", Operator::None, true>,
        Decimal<"OrigIssueAmt", Operator::None, Operator::None, Operator::None, true>,
        UInt32<"CouponPaymentDate", Operator::None, true>,
        Decimal<"CouponRate", Operator::None, Operator::None, Operator::None, true>,
        UInt32<"SettlFixingDate", Operator::None, true>,
        Decimal<"DividendNetPx", Operator::None, Operator::None, Operator::None, true>,
        ByteVector<"SecurityDesc", Operator::None, true>,
        ByteVector<"EncodedSecurityDesc", Operator::None, true>,
        ByteVector<"QuoteText", Operator::None, true>,
        Sequence<
            UInt32<"NoInstrAttrib">,
            Int32<"InstrAttribType", Operator::None, false>,
            ByteVector<"InstrAttribValue", Operator::None, true>>,
        String<"Currency", Operator::None, true>,
        Sequence<
            UInt32<"NoMarketSegments">,
            Decimal<"RoundLot", Operator::None, Operator::None, Operator::None, true>,
            UInt32<"LotDivider", Operator::None, true>,
            Sequence<
            UInt32<"NoTradingSessionRules">,
            String<"TradingSessionID", Operator::None, false>,
            String<"TradingSessionSubID", Operator::None, true>,
            Int32<"SecurityTradingStatus", Operator::None, true>,
            Int32<"OrderNote", Operator::None, true>>>,
        String<"SettlCurrency", Operator::None, true>,
        Int32<"PriceType", Operator::None, true>,
        ByteVector<"StateSecurityID", Operator::None, true>,
        ByteVector<"EncodedShortSecurityDesc", Operator::None, true>,
        ByteVector<"MarketCode", Operator::None, true>,
        Decimal<"MinPriceIncrement", Operator::None, Operator::None, Operator::None, true>,
        Decimal<"MktShareLimit", Operator::None, Operator::None, Operator::None, true>,
        Decimal<"MktShareThreshold", Operator::None, Operator::None, Operator::None, true>,
        Decimal<"MaxOrdersVolume", Operator::None, Operator::None, Operator::None, true>,
        Decimal<"PriceMvmLimit", Operator::None, Operator::None, Operator::None, true>,
        Decimal<"FaceValue", Operator::None, Operator::None, Operator::None, true>,
        Decimal<"BaseSwapPx", Operator::None, Operator::None, Operator::None, true>,
        Decimal<"RepoToPx", Operator::None, Operator::None, Operator::None, true>,
        Decimal<"BuyBackPx", Operator::None, Operator::None, Operator::None, true>,
        UInt32<"BuyBackDate", Operator::None, true>,
        Decimal<"NoSharesIssued", Operator::None, Operator::None, Operator::None, true>,
        Decimal<"HighLimit", Operator::None, Operator::None, Operator::None, true>,
        Decimal<"LowLimit", Operator::None, Operator::None, Operator::None, true>,
        Int32<"NumOfDaysToMaturity", Operator::None, true>
    >;

    // Template: f (ID: 2106)
    using Meta_f = MessageTemplate<2106,
        String<"MessageType", Operator::Constant, false>,
        String<"ApplVerID", Operator::Constant, false>,
        String<"BeginString", Operator::Constant, false>,
        String<"SenderCompID", Operator::Constant, false>,
        UInt32<"MsgSeqNum", Operator::None, false>,
        UInt64<"SendingTime", Operator::None, false>,
        String<"Symbol", Operator::None, false>,
        String<"TradingSessionID", Operator::None, true>,
        String<"TradingSessionSubID", Operator::None, true>,
        Int32<"SecurityTradingStatus", Operator::None, true>,
        UInt32<"AuctionIndicator", Operator::None, true>
    >;

    // Template: h (ID: 2107)
    using Meta_h = MessageTemplate<2107,
        String<"MessageType", Operator::Constant, false>,
        String<"ApplVerID", Operator::Constant, false>,
        String<"BeginString", Operator::Constant, false>,
        String<"SenderCompID", Operator::Constant, false>,
        UInt32<"MsgSeqNum", Operator::None, false>,
        UInt64<"SendingTime", Operator::None, false>,
        Int32<"TradSesStatus", Operator::None, false>,
        String<"Text", Operator::None, true>,
        String<"TradingSessionID", Operator::None, false>
    >;

    // Template: 0 (ID: 2108)
    using Meta_0 = MessageTemplate<2108,
        String<"MessageType", Operator::Constant, false>,
        String<"BeginString", Operator::Constant, false>,
        String<"SenderCompID", Operator::Constant, false>,
        UInt32<"MsgSeqNum", Operator::None, false>,
        UInt64<"SendingTime", Operator::None, false>
    >;

    struct A {
        using Meta = Meta_A;
        using ValuesTuple = fast::MessageDecoder<Meta>::ValuesTuple;

        ValuesTuple m_values;

        auto MessageType() const { return std::get<0>(m_values); }
        auto BeginString() const { return std::get<1>(m_values); }
        auto SenderCompID() const { return std::get<2>(m_values); }
        auto TargetCompID() const { return std::get<3>(m_values); }
        auto MsgSeqNum() const { return std::get<4>(m_values); }
        auto SendingTime() const { return std::get<5>(m_values); }
        auto HeartBtInt() const { return std::get<6>(m_values); }
        auto Username() const { return std::get<7>(m_values); }
        auto Password() const { return std::get<8>(m_values); }
        auto DefaultApplVerID() const { return std::get<9>(m_values); }
    };

    struct _5 {
        using Meta = Meta_5;
        using ValuesTuple = fast::MessageDecoder<Meta>::ValuesTuple;

        ValuesTuple m_values;

        auto MessageType() const { return std::get<0>(m_values); }
        auto BeginString() const { return std::get<1>(m_values); }
        auto SenderCompID() const { return std::get<2>(m_values); }
        auto TargetCompID() const { return std::get<3>(m_values); }
        auto MsgSeqNum() const { return std::get<4>(m_values); }
        auto SendingTime() const { return std::get<5>(m_values); }
        auto Text() const { return std::get<6>(m_values); }
    };

    struct W_Generic {
        using Meta = Meta_W_Generic;
        using ValuesTuple = fast::MessageDecoder<Meta>::ValuesTuple;

        ValuesTuple m_values;

        auto MessageType() const { return std::get<0>(m_values); }
        auto BeginString() const { return std::get<1>(m_values); }
        auto ApplVerID() const { return std::get<2>(m_values); }
        auto SenderCompID() const { return std::get<3>(m_values); }
        auto MsgSeqNum() const { return std::get<4>(m_values); }
        auto SendingTime() const { return std::get<5>(m_values); }
        auto TradingSessionID() const { return std::get<6>(m_values); }
        auto Symbol() const { return std::get<7>(m_values); }
        auto LastMsgSeqNumProcessed() const { return std::get<8>(m_values); }
        auto RptSeq() const { return std::get<9>(m_values); }
        auto LastFragment() const { return std::get<10>(m_values); }
        auto RouteFirst() const { return std::get<11>(m_values); }
        auto TradSesStatus() const { return std::get<12>(m_values); }
        auto MDSecurityTradingStatus() const { return std::get<13>(m_values); }
        auto AuctionIndicator() const { return std::get<14>(m_values); }
        auto NetChgPrevDay() const { return std::get<15>(m_values); }
        auto PriceImprovement() const { return std::get<16>(m_values); }
        struct GroupMDEntriesRow {
            const typename std::tuple_element_t<17, ValuesTuple>::value_type& m_data;
            GroupMDEntriesRow(const typename std::tuple_element_t<17, ValuesTuple>::value_type& data) : m_data(data) {}

            auto MDEntryType() const { return std::get<0>(m_data); }
            auto MDEntryID() const { return std::get<1>(m_data); }
            auto MDEntryDate() const { return std::get<2>(m_data); }
            auto MDEntryTime() const { return std::get<3>(m_data); }
            auto OrigTime() const { return std::get<4>(m_data); }
            auto MDEntryPx() const { return std::get<5>(m_data); }
            auto MDEntrySize() const { return std::get<6>(m_data); }
            auto QuoteCondition() const { return std::get<7>(m_data); }
            auto TradeCondition() const { return std::get<8>(m_data); }
            auto OpenCloseSettlFlag() const { return std::get<9>(m_data); }
            auto OrdType() const { return std::get<10>(m_data); }
            auto EffectiveTime() const { return std::get<11>(m_data); }
            auto StartTime() const { return std::get<12>(m_data); }
            auto AccruedInterestAmt() const { return std::get<13>(m_data); }
            auto ChgFromWAPrice() const { return std::get<14>(m_data); }
            auto ChgOpenInterest() const { return std::get<15>(m_data); }
            auto BidMarketSize() const { return std::get<16>(m_data); }
            auto AskMarketSize() const { return std::get<17>(m_data); }
            auto TotalNumOfTrades() const { return std::get<18>(m_data); }
            auto TradeValue() const { return std::get<19>(m_data); }
            auto Yield() const { return std::get<20>(m_data); }
            auto TotalVolume() const { return std::get<21>(m_data); }
            auto OfferNbOr() const { return std::get<22>(m_data); }
            auto BidNbOr() const { return std::get<23>(m_data); }
            auto ChgFromSettlmnt() const { return std::get<24>(m_data); }
            auto SettlDate() const { return std::get<25>(m_data); }
            auto SettlDate2() const { return std::get<26>(m_data); }
            auto SettleType() const { return std::get<27>(m_data); }
            auto SumQtyOfBest() const { return std::get<28>(m_data); }
            auto OrderSide() const { return std::get<29>(m_data); }
            auto OrderStatus() const { return std::get<30>(m_data); }
            auto MinCurrPx() const { return std::get<31>(m_data); }
            auto IndexCrossRate() const { return std::get<32>(m_data); }
            auto MinCurrPxChgTime() const { return std::get<33>(m_data); }
            auto TradingSession() const { return std::get<34>(m_data); }
            auto SecurityStatistics() const { return std::get<35>(m_data); }
            auto VolumeIndicator() const { return std::get<36>(m_data); }
            auto Price() const { return std::get<37>(m_data); }
            auto PriceType() const { return std::get<38>(m_data); }
            auto NominalValue() const { return std::get<39>(m_data); }
            auto RepoToPx() const { return std::get<40>(m_data); }
            auto BuyBackPx() const { return std::get<41>(m_data); }
            auto BuyBackDate() const { return std::get<42>(m_data); }
            auto CXFlag() const { return std::get<43>(m_data); }
            auto TradingSessionSubID() const { return std::get<44>(m_data); }
            auto PMLUpperLimit() const { return std::get<45>(m_data); }
            auto PMLLowerLimit() const { return std::get<46>(m_data); }
        };
        // Sequence Accessor
        struct GroupMDEntriesAccessor {
            const typename std::tuple_element_t<17, ValuesTuple>& vec;
            size_t size() const { return vec.size(); }
            GroupMDEntriesRow operator[](size_t i) const { return GroupMDEntriesRow(vec[i]); }
            struct Iterator {
                typename std::tuple_element_t<17, ValuesTuple>::const_iterator it;
                bool operator!=(const Iterator& other) const { return it != other.it; }
                void operator++() { ++it; }
                GroupMDEntriesRow operator*() const { return GroupMDEntriesRow(*it); }
            };
            Iterator begin() const { return {vec.begin()}; }
            Iterator end() const { return {vec.end()}; }
        };
        GroupMDEntriesAccessor GroupMDEntries() const { return {std::get<17>(m_values)}; }
    };

    struct X_Generic {
        using Meta = Meta_X_Generic;
        using ValuesTuple = fast::MessageDecoder<Meta>::ValuesTuple;

        ValuesTuple m_values;

        auto MessageType() const { return std::get<0>(m_values); }
        auto ApplVerID() const { return std::get<1>(m_values); }
        auto BeginString() const { return std::get<2>(m_values); }
        auto SenderCompID() const { return std::get<3>(m_values); }
        auto MsgSeqNum() const { return std::get<4>(m_values); }
        auto SendingTime() const { return std::get<5>(m_values); }
        struct GroupMDEntriesRow {
            const typename std::tuple_element_t<6, ValuesTuple>::value_type& m_data;
            GroupMDEntriesRow(const typename std::tuple_element_t<6, ValuesTuple>::value_type& data) : m_data(data) {}

            auto MDUpdateAction() const { return std::get<0>(m_data); }
            auto MDEntryType() const { return std::get<1>(m_data); }
            auto MDEntryID() const { return std::get<2>(m_data); }
            auto RptSeq() const { return std::get<3>(m_data); }
            auto MDEntryDate() const { return std::get<4>(m_data); }
            auto OrigTime() const { return std::get<5>(m_data); }
            auto SettlDate() const { return std::get<6>(m_data); }
            auto SettlDate2() const { return std::get<7>(m_data); }
            auto SettleType() const { return std::get<8>(m_data); }
            auto MDEntryTime() const { return std::get<9>(m_data); }
            auto EffectiveTime() const { return std::get<10>(m_data); }
            auto StartTime() const { return std::get<11>(m_data); }
            auto Symbol() const { return std::get<12>(m_data); }
            auto MDEntryPx() const { return std::get<13>(m_data); }
            auto MDEntrySize() const { return std::get<14>(m_data); }
            auto QuoteCondition() const { return std::get<15>(m_data); }
            auto TradeCondition() const { return std::get<16>(m_data); }
            auto OpenCloseSettlFlag() const { return std::get<17>(m_data); }
            auto OrdType() const { return std::get<18>(m_data); }
            auto NetChgPrevDay() const { return std::get<19>(m_data); }
            auto PriceImprovement() const { return std::get<20>(m_data); }
            auto AccruedInterestAmt() const { return std::get<21>(m_data); }
            auto ChgFromWAPrice() const { return std::get<22>(m_data); }
            auto ChgOpenInterest() const { return std::get<23>(m_data); }
            auto BidMarketSize() const { return std::get<24>(m_data); }
            auto AskMarketSize() const { return std::get<25>(m_data); }
            auto TotalNumOfTrades() const { return std::get<26>(m_data); }
            auto TradeValue() const { return std::get<27>(m_data); }
            auto Yield() const { return std::get<28>(m_data); }
            auto TotalVolume() const { return std::get<29>(m_data); }
            auto OfferNbOr() const { return std::get<30>(m_data); }
            auto BidNbOr() const { return std::get<31>(m_data); }
            auto ChgFromSettlmnt() const { return std::get<32>(m_data); }
            auto SumQtyOfBest() const { return std::get<33>(m_data); }
            auto OrderSide() const { return std::get<34>(m_data); }
            auto OrderStatus() const { return std::get<35>(m_data); }
            auto MinCurrPx() const { return std::get<36>(m_data); }
            auto MinCurrPxChgTime() const { return std::get<37>(m_data); }
            auto IndexCrossRate() const { return std::get<38>(m_data); }
            auto TradingSession() const { return std::get<39>(m_data); }
            auto SecurityStatistics() const { return std::get<40>(m_data); }
            auto VolumeIndicator() const { return std::get<41>(m_data); }
            auto Price() const { return std::get<42>(m_data); }
            auto PriceType() const { return std::get<43>(m_data); }
            auto NominalValue() const { return std::get<44>(m_data); }
            auto RepoToPx() const { return std::get<45>(m_data); }
            auto BuyBackPx() const { return std::get<46>(m_data); }
            auto BuyBackDate() const { return std::get<47>(m_data); }
            auto CXFlag() const { return std::get<48>(m_data); }
            auto RepoTerm() const { return std::get<49>(m_data); }
            auto TradingSessionID() const { return std::get<50>(m_data); }
            auto TradingSessionSubID() const { return std::get<51>(m_data); }
        };
        // Sequence Accessor
        struct GroupMDEntriesAccessor {
            const typename std::tuple_element_t<6, ValuesTuple>& vec;
            size_t size() const { return vec.size(); }
            GroupMDEntriesRow operator[](size_t i) const { return GroupMDEntriesRow(vec[i]); }
            struct Iterator {
                typename std::tuple_element_t<6, ValuesTuple>::const_iterator it;
                bool operator!=(const Iterator& other) const { return it != other.it; }
                void operator++() { ++it; }
                GroupMDEntriesRow operator*() const { return GroupMDEntriesRow(*it); }
            };
            Iterator begin() const { return {vec.begin()}; }
            Iterator end() const { return {vec.end()}; }
        };
        GroupMDEntriesAccessor GroupMDEntries() const { return {std::get<6>(m_values)}; }
    };

    struct W_OLS_FOND {
        using Meta = Meta_W_OLS_FOND;
        using ValuesTuple = fast::MessageDecoder<Meta>::ValuesTuple;

        ValuesTuple m_values;

        auto MessageType() const { return std::get<0>(m_values); }
        auto BeginString() const { return std::get<1>(m_values); }
        auto ApplVerID() const { return std::get<2>(m_values); }
        auto SenderCompID() const { return std::get<3>(m_values); }
        auto MsgSeqNum() const { return std::get<4>(m_values); }
        auto SendingTime() const { return std::get<5>(m_values); }
        auto LastMsgSeqNumProcessed() const { return std::get<6>(m_values); }
        auto RptSeq() const { return std::get<7>(m_values); }
        auto LastFragment() const { return std::get<8>(m_values); }
        auto RouteFirst() const { return std::get<9>(m_values); }
        auto TradSesStatus() const { return std::get<10>(m_values); }
        auto TradingSessionID() const { return std::get<11>(m_values); }
        auto Symbol() const { return std::get<12>(m_values); }
        auto MDSecurityTradingStatus() const { return std::get<13>(m_values); }
        auto AuctionIndicator() const { return std::get<14>(m_values); }
        struct GroupMDEntriesRow {
            const typename std::tuple_element_t<15, ValuesTuple>::value_type& m_data;
            GroupMDEntriesRow(const typename std::tuple_element_t<15, ValuesTuple>::value_type& data) : m_data(data) {}

            auto MDEntryType() const { return std::get<0>(m_data); }
            auto MDEntryID() const { return std::get<1>(m_data); }
            auto MDEntryDate() const { return std::get<2>(m_data); }
            auto MDEntryTime() const { return std::get<3>(m_data); }
            auto OrigTime() const { return std::get<4>(m_data); }
            auto MDEntryPx() const { return std::get<5>(m_data); }
            auto MDEntrySize() const { return std::get<6>(m_data); }
            auto Yield() const { return std::get<7>(m_data); }
            auto OrderStatus() const { return std::get<8>(m_data); }
            auto OrdType() const { return std::get<9>(m_data); }
            auto TotalVolume() const { return std::get<10>(m_data); }
            auto TradingSession() const { return std::get<11>(m_data); }
            auto SecurityStatistics() const { return std::get<12>(m_data); }
            auto LiquidityType() const { return std::get<13>(m_data); }
            auto TradingSessionSubID() const { return std::get<14>(m_data); }
            auto TradeSessionDate() const { return std::get<15>(m_data); }
        };
        // Sequence Accessor
        struct GroupMDEntriesAccessor {
            const typename std::tuple_element_t<15, ValuesTuple>& vec;
            size_t size() const { return vec.size(); }
            GroupMDEntriesRow operator[](size_t i) const { return GroupMDEntriesRow(vec[i]); }
            struct Iterator {
                typename std::tuple_element_t<15, ValuesTuple>::const_iterator it;
                bool operator!=(const Iterator& other) const { return it != other.it; }
                void operator++() { ++it; }
                GroupMDEntriesRow operator*() const { return GroupMDEntriesRow(*it); }
            };
            Iterator begin() const { return {vec.begin()}; }
            Iterator end() const { return {vec.end()}; }
        };
        GroupMDEntriesAccessor GroupMDEntries() const { return {std::get<15>(m_values)}; }
    };

    struct W_OLS_CURR {
        using Meta = Meta_W_OLS_CURR;
        using ValuesTuple = fast::MessageDecoder<Meta>::ValuesTuple;

        ValuesTuple m_values;

        auto MessageType() const { return std::get<0>(m_values); }
        auto BeginString() const { return std::get<1>(m_values); }
        auto ApplVerID() const { return std::get<2>(m_values); }
        auto SenderCompID() const { return std::get<3>(m_values); }
        auto MsgSeqNum() const { return std::get<4>(m_values); }
        auto SendingTime() const { return std::get<5>(m_values); }
        auto LastMsgSeqNumProcessed() const { return std::get<6>(m_values); }
        auto RptSeq() const { return std::get<7>(m_values); }
        auto LastFragment() const { return std::get<8>(m_values); }
        auto RouteFirst() const { return std::get<9>(m_values); }
        auto TradSesStatus() const { return std::get<10>(m_values); }
        auto TradingSessionID() const { return std::get<11>(m_values); }
        auto Symbol() const { return std::get<12>(m_values); }
        auto MDSecurityTradingStatus() const { return std::get<13>(m_values); }
        struct GroupMDEntriesRow {
            const typename std::tuple_element_t<14, ValuesTuple>::value_type& m_data;
            GroupMDEntriesRow(const typename std::tuple_element_t<14, ValuesTuple>::value_type& data) : m_data(data) {}

            auto MDEntryType() const { return std::get<0>(m_data); }
            auto MDEntryID() const { return std::get<1>(m_data); }
            auto MDEntryDate() const { return std::get<2>(m_data); }
            auto MDEntryTime() const { return std::get<3>(m_data); }
            auto OrigTime() const { return std::get<4>(m_data); }
            auto MDEntryPx() const { return std::get<5>(m_data); }
            auto MDEntrySize() const { return std::get<6>(m_data); }
            auto OrderStatus() const { return std::get<7>(m_data); }
            auto TradingSession() const { return std::get<8>(m_data); }
            auto SecurityStatistics() const { return std::get<9>(m_data); }
            auto TradingSessionSubID() const { return std::get<10>(m_data); }
        };
        // Sequence Accessor
        struct GroupMDEntriesAccessor {
            const typename std::tuple_element_t<14, ValuesTuple>& vec;
            size_t size() const { return vec.size(); }
            GroupMDEntriesRow operator[](size_t i) const { return GroupMDEntriesRow(vec[i]); }
            struct Iterator {
                typename std::tuple_element_t<14, ValuesTuple>::const_iterator it;
                bool operator!=(const Iterator& other) const { return it != other.it; }
                void operator++() { ++it; }
                GroupMDEntriesRow operator*() const { return GroupMDEntriesRow(*it); }
            };
            Iterator begin() const { return {vec.begin()}; }
            Iterator end() const { return {vec.end()}; }
        };
        GroupMDEntriesAccessor GroupMDEntries() const { return {std::get<14>(m_values)}; }
    };

    struct W_TLS_FOND {
        using Meta = Meta_W_TLS_FOND;
        using ValuesTuple = fast::MessageDecoder<Meta>::ValuesTuple;

        ValuesTuple m_values;

        auto MessageType() const { return std::get<0>(m_values); }
        auto BeginString() const { return std::get<1>(m_values); }
        auto ApplVerID() const { return std::get<2>(m_values); }
        auto SenderCompID() const { return std::get<3>(m_values); }
        auto MsgSeqNum() const { return std::get<4>(m_values); }
        auto SendingTime() const { return std::get<5>(m_values); }
        auto LastMsgSeqNumProcessed() const { return std::get<6>(m_values); }
        auto RptSeq() const { return std::get<7>(m_values); }
        auto LastFragment() const { return std::get<8>(m_values); }
        auto RouteFirst() const { return std::get<9>(m_values); }
        auto TradSesStatus() const { return std::get<10>(m_values); }
        auto TradingSessionID() const { return std::get<11>(m_values); }
        auto Symbol() const { return std::get<12>(m_values); }
        auto MDSecurityTradingStatus() const { return std::get<13>(m_values); }
        auto AuctionIndicator() const { return std::get<14>(m_values); }
        struct GroupMDEntriesRow {
            const typename std::tuple_element_t<15, ValuesTuple>::value_type& m_data;
            GroupMDEntriesRow(const typename std::tuple_element_t<15, ValuesTuple>::value_type& data) : m_data(data) {}

            auto MDEntryType() const { return std::get<0>(m_data); }
            auto MDEntryID() const { return std::get<1>(m_data); }
            auto MDEntryDate() const { return std::get<2>(m_data); }
            auto MDEntryTime() const { return std::get<3>(m_data); }
            auto OrigTime() const { return std::get<4>(m_data); }
            auto OrderSide() const { return std::get<5>(m_data); }
            auto MDEntryPx() const { return std::get<6>(m_data); }
            auto MDEntrySize() const { return std::get<7>(m_data); }
            auto AccruedInterestAmt() const { return std::get<8>(m_data); }
            auto TradeValue() const { return std::get<9>(m_data); }
            auto Yield() const { return std::get<10>(m_data); }
            auto SettlDate() const { return std::get<11>(m_data); }
            auto SettleType() const { return std::get<12>(m_data); }
            auto Price() const { return std::get<13>(m_data); }
            auto PriceType() const { return std::get<14>(m_data); }
            auto RepoToPx() const { return std::get<15>(m_data); }
            auto BuyBackPx() const { return std::get<16>(m_data); }
            auto BuyBackDate() const { return std::get<17>(m_data); }
            auto TotalVolume() const { return std::get<18>(m_data); }
            auto RepoTerm() const { return std::get<19>(m_data); }
            auto TradingSession() const { return std::get<20>(m_data); }
            auto SecurityStatistics() const { return std::get<21>(m_data); }
            auto TradingSessionSubID() const { return std::get<22>(m_data); }
            auto RefOrderID() const { return std::get<23>(m_data); }
            auto TradeSessionDate() const { return std::get<24>(m_data); }
        };
        // Sequence Accessor
        struct GroupMDEntriesAccessor {
            const typename std::tuple_element_t<15, ValuesTuple>& vec;
            size_t size() const { return vec.size(); }
            GroupMDEntriesRow operator[](size_t i) const { return GroupMDEntriesRow(vec[i]); }
            struct Iterator {
                typename std::tuple_element_t<15, ValuesTuple>::const_iterator it;
                bool operator!=(const Iterator& other) const { return it != other.it; }
                void operator++() { ++it; }
                GroupMDEntriesRow operator*() const { return GroupMDEntriesRow(*it); }
            };
            Iterator begin() const { return {vec.begin()}; }
            Iterator end() const { return {vec.end()}; }
        };
        GroupMDEntriesAccessor GroupMDEntries() const { return {std::get<15>(m_values)}; }
    };

    struct W_TLS_CURR {
        using Meta = Meta_W_TLS_CURR;
        using ValuesTuple = fast::MessageDecoder<Meta>::ValuesTuple;

        ValuesTuple m_values;

        auto MessageType() const { return std::get<0>(m_values); }
        auto BeginString() const { return std::get<1>(m_values); }
        auto ApplVerID() const { return std::get<2>(m_values); }
        auto SenderCompID() const { return std::get<3>(m_values); }
        auto MsgSeqNum() const { return std::get<4>(m_values); }
        auto SendingTime() const { return std::get<5>(m_values); }
        auto LastMsgSeqNumProcessed() const { return std::get<6>(m_values); }
        auto RptSeq() const { return std::get<7>(m_values); }
        auto LastFragment() const { return std::get<8>(m_values); }
        auto RouteFirst() const { return std::get<9>(m_values); }
        auto TradSesStatus() const { return std::get<10>(m_values); }
        auto TradingSessionID() const { return std::get<11>(m_values); }
        auto Symbol() const { return std::get<12>(m_values); }
        auto MDSecurityTradingStatus() const { return std::get<13>(m_values); }
        struct GroupMDEntriesRow {
            const typename std::tuple_element_t<14, ValuesTuple>::value_type& m_data;
            GroupMDEntriesRow(const typename std::tuple_element_t<14, ValuesTuple>::value_type& data) : m_data(data) {}

            auto MDEntryType() const { return std::get<0>(m_data); }
            auto MDEntryID() const { return std::get<1>(m_data); }
            auto MDEntryDate() const { return std::get<2>(m_data); }
            auto MDEntryTime() const { return std::get<3>(m_data); }
            auto OrigTime() const { return std::get<4>(m_data); }
            auto OrderSide() const { return std::get<5>(m_data); }
            auto MDEntryPx() const { return std::get<6>(m_data); }
            auto MDEntrySize() const { return std::get<7>(m_data); }
            auto TradeValue() const { return std::get<8>(m_data); }
            auto SettlDate() const { return std::get<9>(m_data); }
            auto SettleType() const { return std::get<10>(m_data); }
            auto Price() const { return std::get<11>(m_data); }
            auto PriceType() const { return std::get<12>(m_data); }
            auto RepoToPx() const { return std::get<13>(m_data); }
            auto BuyBackPx() const { return std::get<14>(m_data); }
            auto BuyBackDate() const { return std::get<15>(m_data); }
            auto TradingSession() const { return std::get<16>(m_data); }
            auto SecurityStatistics() const { return std::get<17>(m_data); }
            auto TradingSessionSubID() const { return std::get<18>(m_data); }
            auto RefOrderID() const { return std::get<19>(m_data); }
        };
        // Sequence Accessor
        struct GroupMDEntriesAccessor {
            const typename std::tuple_element_t<14, ValuesTuple>& vec;
            size_t size() const { return vec.size(); }
            GroupMDEntriesRow operator[](size_t i) const { return GroupMDEntriesRow(vec[i]); }
            struct Iterator {
                typename std::tuple_element_t<14, ValuesTuple>::const_iterator it;
                bool operator!=(const Iterator& other) const { return it != other.it; }
                void operator++() { ++it; }
                GroupMDEntriesRow operator*() const { return GroupMDEntriesRow(*it); }
            };
            Iterator begin() const { return {vec.begin()}; }
            Iterator end() const { return {vec.end()}; }
        };
        GroupMDEntriesAccessor GroupMDEntries() const { return {std::get<14>(m_values)}; }
    };

    struct X_MSR_FOND {
        using Meta = Meta_X_MSR_FOND;
        using ValuesTuple = fast::MessageDecoder<Meta>::ValuesTuple;

        ValuesTuple m_values;

        auto MessageType() const { return std::get<0>(m_values); }
        auto ApplVerID() const { return std::get<1>(m_values); }
        auto BeginString() const { return std::get<2>(m_values); }
        auto SenderCompID() const { return std::get<3>(m_values); }
        auto MsgSeqNum() const { return std::get<4>(m_values); }
        auto SendingTime() const { return std::get<5>(m_values); }
        auto LastUpdateTime() const { return std::get<6>(m_values); }
        struct GroupMDEntriesRow {
            const typename std::tuple_element_t<7, ValuesTuple>::value_type& m_data;
            GroupMDEntriesRow(const typename std::tuple_element_t<7, ValuesTuple>::value_type& data) : m_data(data) {}

            auto MDUpdateAction() const { return std::get<0>(m_data); }
            auto MDEntryType() const { return std::get<1>(m_data); }
            auto MDEntryID() const { return std::get<2>(m_data); }
            auto Symbol() const { return std::get<3>(m_data); }
            auto RptSeq() const { return std::get<4>(m_data); }
            auto TotalNumOfTrades() const { return std::get<5>(m_data); }
            auto TradeValue() const { return std::get<6>(m_data); }
            auto OfferNbOr() const { return std::get<7>(m_data); }
            auto BidNbOr() const { return std::get<8>(m_data); }
            auto MDEntryPx() const { return std::get<9>(m_data); }
            auto MDEntrySize() const { return std::get<10>(m_data); }
            auto MDEntryDate() const { return std::get<11>(m_data); }
            auto MDEntryTime() const { return std::get<12>(m_data); }
            auto StartTime() const { return std::get<13>(m_data); }
            auto QuoteCondition() const { return std::get<14>(m_data); }
            auto TradeCondition() const { return std::get<15>(m_data); }
            auto OpenCloseSettlFlag() const { return std::get<16>(m_data); }
            auto NetChgPrevDay() const { return std::get<17>(m_data); }
            auto PriceImprovement() const { return std::get<18>(m_data); }
            auto AccruedInterestAmt() const { return std::get<19>(m_data); }
            auto ChgFromWAPrice() const { return std::get<20>(m_data); }
            auto ChgOpenInterest() const { return std::get<21>(m_data); }
            auto BidMarketSize() const { return std::get<22>(m_data); }
            auto AskMarketSize() const { return std::get<23>(m_data); }
            auto Yield() const { return std::get<24>(m_data); }
            auto ChgFromSettlmnt() const { return std::get<25>(m_data); }
            auto MinCurrPx() const { return std::get<26>(m_data); }
            auto MinCurrPxChgTime() const { return std::get<27>(m_data); }
            auto IndexCrossRate() const { return std::get<28>(m_data); }
            auto TradingSession() const { return std::get<29>(m_data); }
            auto SecurityStatistics() const { return std::get<30>(m_data); }
            auto VolumeIndicator() const { return std::get<31>(m_data); }
            auto SettlDate() const { return std::get<32>(m_data); }
            auto SettlDate2() const { return std::get<33>(m_data); }
            auto SettleType() const { return std::get<34>(m_data); }
            auto CXFlag() const { return std::get<35>(m_data); }
            auto TradingSessionID() const { return std::get<36>(m_data); }
            auto TradingSessionSubID() const { return std::get<37>(m_data); }
            auto PMLUpperLimit() const { return std::get<38>(m_data); }
            auto PMLLowerLimit() const { return std::get<39>(m_data); }
        };
        // Sequence Accessor
        struct GroupMDEntriesAccessor {
            const typename std::tuple_element_t<7, ValuesTuple>& vec;
            size_t size() const { return vec.size(); }
            GroupMDEntriesRow operator[](size_t i) const { return GroupMDEntriesRow(vec[i]); }
            struct Iterator {
                typename std::tuple_element_t<7, ValuesTuple>::const_iterator it;
                bool operator!=(const Iterator& other) const { return it != other.it; }
                void operator++() { ++it; }
                GroupMDEntriesRow operator*() const { return GroupMDEntriesRow(*it); }
            };
            Iterator begin() const { return {vec.begin()}; }
            Iterator end() const { return {vec.end()}; }
        };
        GroupMDEntriesAccessor GroupMDEntries() const { return {std::get<7>(m_values)}; }
    };

    struct X_MSR_CURR {
        using Meta = Meta_X_MSR_CURR;
        using ValuesTuple = fast::MessageDecoder<Meta>::ValuesTuple;

        ValuesTuple m_values;

        auto MessageType() const { return std::get<0>(m_values); }
        auto ApplVerID() const { return std::get<1>(m_values); }
        auto BeginString() const { return std::get<2>(m_values); }
        auto SenderCompID() const { return std::get<3>(m_values); }
        auto MsgSeqNum() const { return std::get<4>(m_values); }
        auto SendingTime() const { return std::get<5>(m_values); }
        auto LastUpdateTime() const { return std::get<6>(m_values); }
        struct GroupMDEntriesRow {
            const typename std::tuple_element_t<7, ValuesTuple>::value_type& m_data;
            GroupMDEntriesRow(const typename std::tuple_element_t<7, ValuesTuple>::value_type& data) : m_data(data) {}

            auto MDUpdateAction() const { return std::get<0>(m_data); }
            auto MDEntryType() const { return std::get<1>(m_data); }
            auto MDEntryID() const { return std::get<2>(m_data); }
            auto Symbol() const { return std::get<3>(m_data); }
            auto RptSeq() const { return std::get<4>(m_data); }
            auto TotalNumOfTrades() const { return std::get<5>(m_data); }
            auto TradeValue() const { return std::get<6>(m_data); }
            auto OfferNbOr() const { return std::get<7>(m_data); }
            auto BidNbOr() const { return std::get<8>(m_data); }
            auto MDEntryPx() const { return std::get<9>(m_data); }
            auto MDEntrySize() const { return std::get<10>(m_data); }
            auto MDEntryDate() const { return std::get<11>(m_data); }
            auto MDEntryTime() const { return std::get<12>(m_data); }
            auto StartTime() const { return std::get<13>(m_data); }
            auto QuoteCondition() const { return std::get<14>(m_data); }
            auto TradeCondition() const { return std::get<15>(m_data); }
            auto OpenCloseSettlFlag() const { return std::get<16>(m_data); }
            auto NetChgPrevDay() const { return std::get<17>(m_data); }
            auto ChgFromWAPrice() const { return std::get<18>(m_data); }
            auto ChgOpenInterest() const { return std::get<19>(m_data); }
            auto BidMarketSize() const { return std::get<20>(m_data); }
            auto AskMarketSize() const { return std::get<21>(m_data); }
            auto ChgFromSettlmnt() const { return std::get<22>(m_data); }
            auto SettlDate() const { return std::get<23>(m_data); }
            auto SettlDate2() const { return std::get<24>(m_data); }
            auto SettleType() const { return std::get<25>(m_data); }
            auto CXFlag() const { return std::get<26>(m_data); }
            auto TradingSessionID() const { return std::get<27>(m_data); }
            auto TradingSessionSubID() const { return std::get<28>(m_data); }
            auto TradingSession() const { return std::get<29>(m_data); }
            auto SecurityStatistics() const { return std::get<30>(m_data); }
            auto PMLUpperLimit() const { return std::get<31>(m_data); }
            auto PMLLowerLimit() const { return std::get<32>(m_data); }
        };
        // Sequence Accessor
        struct GroupMDEntriesAccessor {
            const typename std::tuple_element_t<7, ValuesTuple>& vec;
            size_t size() const { return vec.size(); }
            GroupMDEntriesRow operator[](size_t i) const { return GroupMDEntriesRow(vec[i]); }
            struct Iterator {
                typename std::tuple_element_t<7, ValuesTuple>::const_iterator it;
                bool operator!=(const Iterator& other) const { return it != other.it; }
                void operator++() { ++it; }
                GroupMDEntriesRow operator*() const { return GroupMDEntriesRow(*it); }
            };
            Iterator begin() const { return {vec.begin()}; }
            Iterator end() const { return {vec.end()}; }
        };
        GroupMDEntriesAccessor GroupMDEntries() const { return {std::get<7>(m_values)}; }
    };

    struct X_OLR_FOND {
        using Meta = Meta_X_OLR_FOND;
        using ValuesTuple = fast::MessageDecoder<Meta>::ValuesTuple;

        ValuesTuple m_values;

        auto MessageType() const { return std::get<0>(m_values); }
        auto ApplVerID() const { return std::get<1>(m_values); }
        auto BeginString() const { return std::get<2>(m_values); }
        auto SenderCompID() const { return std::get<3>(m_values); }
        auto MsgSeqNum() const { return std::get<4>(m_values); }
        auto SendingTime() const { return std::get<5>(m_values); }
        struct GroupMDEntriesRow {
            const typename std::tuple_element_t<6, ValuesTuple>::value_type& m_data;
            GroupMDEntriesRow(const typename std::tuple_element_t<6, ValuesTuple>::value_type& data) : m_data(data) {}

            auto MDUpdateAction() const { return std::get<0>(m_data); }
            auto MDEntryType() const { return std::get<1>(m_data); }
            auto MDEntryID() const { return std::get<2>(m_data); }
            auto Symbol() const { return std::get<3>(m_data); }
            auto RptSeq() const { return std::get<4>(m_data); }
            auto MDEntryPx() const { return std::get<5>(m_data); }
            auto MDEntrySize() const { return std::get<6>(m_data); }
            auto MDEntryDate() const { return std::get<7>(m_data); }
            auto MDEntryTime() const { return std::get<8>(m_data); }
            auto OrigTime() const { return std::get<9>(m_data); }
            auto Yield() const { return std::get<10>(m_data); }
            auto OrderStatus() const { return std::get<11>(m_data); }
            auto OrdType() const { return std::get<12>(m_data); }
            auto TotalVolume() const { return std::get<13>(m_data); }
            auto TradingSession() const { return std::get<14>(m_data); }
            auto SecurityStatistics() const { return std::get<15>(m_data); }
            auto LiquidityType() const { return std::get<16>(m_data); }
            auto TradingSessionID() const { return std::get<17>(m_data); }
            auto TradingSessionSubID() const { return std::get<18>(m_data); }
            auto TradeSessionDate() const { return std::get<19>(m_data); }
        };
        // Sequence Accessor
        struct GroupMDEntriesAccessor {
            const typename std::tuple_element_t<6, ValuesTuple>& vec;
            size_t size() const { return vec.size(); }
            GroupMDEntriesRow operator[](size_t i) const { return GroupMDEntriesRow(vec[i]); }
            struct Iterator {
                typename std::tuple_element_t<6, ValuesTuple>::const_iterator it;
                bool operator!=(const Iterator& other) const { return it != other.it; }
                void operator++() { ++it; }
                GroupMDEntriesRow operator*() const { return GroupMDEntriesRow(*it); }
            };
            Iterator begin() const { return {vec.begin()}; }
            Iterator end() const { return {vec.end()}; }
        };
        GroupMDEntriesAccessor GroupMDEntries() const { return {std::get<6>(m_values)}; }
    };

    struct X_OLR_CURR {
        using Meta = Meta_X_OLR_CURR;
        using ValuesTuple = fast::MessageDecoder<Meta>::ValuesTuple;

        ValuesTuple m_values;

        auto MessageType() const { return std::get<0>(m_values); }
        auto ApplVerID() const { return std::get<1>(m_values); }
        auto BeginString() const { return std::get<2>(m_values); }
        auto SenderCompID() const { return std::get<3>(m_values); }
        auto MsgSeqNum() const { return std::get<4>(m_values); }
        auto SendingTime() const { return std::get<5>(m_values); }
        struct GroupMDEntriesRow {
            const typename std::tuple_element_t<6, ValuesTuple>::value_type& m_data;
            GroupMDEntriesRow(const typename std::tuple_element_t<6, ValuesTuple>::value_type& data) : m_data(data) {}

            auto MDUpdateAction() const { return std::get<0>(m_data); }
            auto MDEntryType() const { return std::get<1>(m_data); }
            auto MDEntryID() const { return std::get<2>(m_data); }
            auto Symbol() const { return std::get<3>(m_data); }
            auto RptSeq() const { return std::get<4>(m_data); }
            auto MDEntryPx() const { return std::get<5>(m_data); }
            auto MDEntrySize() const { return std::get<6>(m_data); }
            auto MDEntryDate() const { return std::get<7>(m_data); }
            auto MDEntryTime() const { return std::get<8>(m_data); }
            auto OrigTime() const { return std::get<9>(m_data); }
            auto OrderStatus() const { return std::get<10>(m_data); }
            auto TradingSessionID() const { return std::get<11>(m_data); }
            auto TradingSessionSubID() const { return std::get<12>(m_data); }
            auto TradingSession() const { return std::get<13>(m_data); }
            auto SecurityStatistics() const { return std::get<14>(m_data); }
        };
        // Sequence Accessor
        struct GroupMDEntriesAccessor {
            const typename std::tuple_element_t<6, ValuesTuple>& vec;
            size_t size() const { return vec.size(); }
            GroupMDEntriesRow operator[](size_t i) const { return GroupMDEntriesRow(vec[i]); }
            struct Iterator {
                typename std::tuple_element_t<6, ValuesTuple>::const_iterator it;
                bool operator!=(const Iterator& other) const { return it != other.it; }
                void operator++() { ++it; }
                GroupMDEntriesRow operator*() const { return GroupMDEntriesRow(*it); }
            };
            Iterator begin() const { return {vec.begin()}; }
            Iterator end() const { return {vec.end()}; }
        };
        GroupMDEntriesAccessor GroupMDEntries() const { return {std::get<6>(m_values)}; }
    };

    struct X_TLR_FOND {
        using Meta = Meta_X_TLR_FOND;
        using ValuesTuple = fast::MessageDecoder<Meta>::ValuesTuple;

        ValuesTuple m_values;

        auto MessageType() const { return std::get<0>(m_values); }
        auto ApplVerID() const { return std::get<1>(m_values); }
        auto BeginString() const { return std::get<2>(m_values); }
        auto SenderCompID() const { return std::get<3>(m_values); }
        auto MsgSeqNum() const { return std::get<4>(m_values); }
        auto SendingTime() const { return std::get<5>(m_values); }
        struct GroupMDEntriesRow {
            const typename std::tuple_element_t<6, ValuesTuple>::value_type& m_data;
            GroupMDEntriesRow(const typename std::tuple_element_t<6, ValuesTuple>::value_type& data) : m_data(data) {}

            auto MDUpdateAction() const { return std::get<0>(m_data); }
            auto MDEntryType() const { return std::get<1>(m_data); }
            auto MDEntryID() const { return std::get<2>(m_data); }
            auto Symbol() const { return std::get<3>(m_data); }
            auto RptSeq() const { return std::get<4>(m_data); }
            auto OrderSide() const { return std::get<5>(m_data); }
            auto MDEntryPx() const { return std::get<6>(m_data); }
            auto MDEntrySize() const { return std::get<7>(m_data); }
            auto RefOrderID() const { return std::get<8>(m_data); }
            auto MDEntryDate() const { return std::get<9>(m_data); }
            auto MDEntryTime() const { return std::get<10>(m_data); }
            auto OrigTime() const { return std::get<11>(m_data); }
            auto AccruedInterestAmt() const { return std::get<12>(m_data); }
            auto TradeValue() const { return std::get<13>(m_data); }
            auto Yield() const { return std::get<14>(m_data); }
            auto SettlDate() const { return std::get<15>(m_data); }
            auto SettleType() const { return std::get<16>(m_data); }
            auto Price() const { return std::get<17>(m_data); }
            auto PriceType() const { return std::get<18>(m_data); }
            auto RepoToPx() const { return std::get<19>(m_data); }
            auto BuyBackPx() const { return std::get<20>(m_data); }
            auto BuyBackDate() const { return std::get<21>(m_data); }
            auto RepoTerm() const { return std::get<22>(m_data); }
            auto TotalVolume() const { return std::get<23>(m_data); }
            auto TradingSession() const { return std::get<24>(m_data); }
            auto SecurityStatistics() const { return std::get<25>(m_data); }
            auto TradingSessionID() const { return std::get<26>(m_data); }
            auto TradingSessionSubID() const { return std::get<27>(m_data); }
            auto TradeSessionDate() const { return std::get<28>(m_data); }
        };
        // Sequence Accessor
        struct GroupMDEntriesAccessor {
            const typename std::tuple_element_t<6, ValuesTuple>& vec;
            size_t size() const { return vec.size(); }
            GroupMDEntriesRow operator[](size_t i) const { return GroupMDEntriesRow(vec[i]); }
            struct Iterator {
                typename std::tuple_element_t<6, ValuesTuple>::const_iterator it;
                bool operator!=(const Iterator& other) const { return it != other.it; }
                void operator++() { ++it; }
                GroupMDEntriesRow operator*() const { return GroupMDEntriesRow(*it); }
            };
            Iterator begin() const { return {vec.begin()}; }
            Iterator end() const { return {vec.end()}; }
        };
        GroupMDEntriesAccessor GroupMDEntries() const { return {std::get<6>(m_values)}; }
    };

    struct X_TLR_CURR {
        using Meta = Meta_X_TLR_CURR;
        using ValuesTuple = fast::MessageDecoder<Meta>::ValuesTuple;

        ValuesTuple m_values;

        auto MessageType() const { return std::get<0>(m_values); }
        auto ApplVerID() const { return std::get<1>(m_values); }
        auto BeginString() const { return std::get<2>(m_values); }
        auto SenderCompID() const { return std::get<3>(m_values); }
        auto MsgSeqNum() const { return std::get<4>(m_values); }
        auto SendingTime() const { return std::get<5>(m_values); }
        struct GroupMDEntriesRow {
            const typename std::tuple_element_t<6, ValuesTuple>::value_type& m_data;
            GroupMDEntriesRow(const typename std::tuple_element_t<6, ValuesTuple>::value_type& data) : m_data(data) {}

            auto MDUpdateAction() const { return std::get<0>(m_data); }
            auto MDEntryType() const { return std::get<1>(m_data); }
            auto MDEntryID() const { return std::get<2>(m_data); }
            auto Symbol() const { return std::get<3>(m_data); }
            auto RptSeq() const { return std::get<4>(m_data); }
            auto OrderSide() const { return std::get<5>(m_data); }
            auto MDEntryPx() const { return std::get<6>(m_data); }
            auto MDEntrySize() const { return std::get<7>(m_data); }
            auto RefOrderID() const { return std::get<8>(m_data); }
            auto MDEntryDate() const { return std::get<9>(m_data); }
            auto MDEntryTime() const { return std::get<10>(m_data); }
            auto OrigTime() const { return std::get<11>(m_data); }
            auto TradeValue() const { return std::get<12>(m_data); }
            auto SettlDate() const { return std::get<13>(m_data); }
            auto SettleType() const { return std::get<14>(m_data); }
            auto Price() const { return std::get<15>(m_data); }
            auto PriceType() const { return std::get<16>(m_data); }
            auto RepoToPx() const { return std::get<17>(m_data); }
            auto BuyBackPx() const { return std::get<18>(m_data); }
            auto BuyBackDate() const { return std::get<19>(m_data); }
            auto TradingSessionID() const { return std::get<20>(m_data); }
            auto TradingSessionSubID() const { return std::get<21>(m_data); }
            auto TradingSession() const { return std::get<22>(m_data); }
            auto SecurityStatistics() const { return std::get<23>(m_data); }
        };
        // Sequence Accessor
        struct GroupMDEntriesAccessor {
            const typename std::tuple_element_t<6, ValuesTuple>& vec;
            size_t size() const { return vec.size(); }
            GroupMDEntriesRow operator[](size_t i) const { return GroupMDEntriesRow(vec[i]); }
            struct Iterator {
                typename std::tuple_element_t<6, ValuesTuple>::const_iterator it;
                bool operator!=(const Iterator& other) const { return it != other.it; }
                void operator++() { ++it; }
                GroupMDEntriesRow operator*() const { return GroupMDEntriesRow(*it); }
            };
            Iterator begin() const { return {vec.begin()}; }
            Iterator end() const { return {vec.end()}; }
        };
        GroupMDEntriesAccessor GroupMDEntries() const { return {std::get<6>(m_values)}; }
    };

    struct d {
        using Meta = Meta_d;
        using ValuesTuple = fast::MessageDecoder<Meta>::ValuesTuple;

        ValuesTuple m_values;

        auto MessageType() const { return std::get<0>(m_values); }
        auto ApplVerID() const { return std::get<1>(m_values); }
        auto BeginString() const { return std::get<2>(m_values); }
        auto SenderCompID() const { return std::get<3>(m_values); }
        auto MsgSeqNum() const { return std::get<4>(m_values); }
        auto SendingTime() const { return std::get<5>(m_values); }
        auto MessageEncoding() const { return std::get<6>(m_values); }
        auto TotNumReports() const { return std::get<7>(m_values); }
        auto Symbol() const { return std::get<8>(m_values); }
        auto SecurityID() const { return std::get<9>(m_values); }
        auto SecurityIDSource() const { return std::get<10>(m_values); }
        auto Product() const { return std::get<11>(m_values); }
        auto EveningSession() const { return std::get<12>(m_values); }
        auto MorningSession() const { return std::get<13>(m_values); }
        auto WeekendSession() const { return std::get<14>(m_values); }
        auto QualifiedInvestor() const { return std::get<15>(m_values); }
        auto ComplexProduct() const { return std::get<16>(m_values); }
        auto Asset() const { return std::get<17>(m_values); }
        auto Subordbond() const { return std::get<18>(m_values); }
        auto GcPoolId() const { return std::get<19>(m_values); }
        auto HighRisk() const { return std::get<20>(m_values); }
        auto CouponStartDate() const { return std::get<21>(m_values); }
        auto CFICode() const { return std::get<22>(m_values); }
        auto SecurityType() const { return std::get<23>(m_values); }
        auto MaturityDate() const { return std::get<24>(m_values); }
        auto SettlDate() const { return std::get<25>(m_values); }
        auto SettleType() const { return std::get<26>(m_values); }
        auto OrigIssueAmt() const { return std::get<27>(m_values); }
        auto CouponPaymentDate() const { return std::get<28>(m_values); }
        auto CouponRate() const { return std::get<29>(m_values); }
        auto SettlFixingDate() const { return std::get<30>(m_values); }
        auto DividendNetPx() const { return std::get<31>(m_values); }
        auto SecurityDesc() const { return std::get<32>(m_values); }
        auto EncodedSecurityDesc() const { return std::get<33>(m_values); }
        auto QuoteText() const { return std::get<34>(m_values); }
        struct GroupInstrAttribRow {
            const typename std::tuple_element_t<35, ValuesTuple>::value_type& m_data;
            GroupInstrAttribRow(const typename std::tuple_element_t<35, ValuesTuple>::value_type& data) : m_data(data) {}

            auto InstrAttribType() const { return std::get<0>(m_data); }
            auto InstrAttribValue() const { return std::get<1>(m_data); }
        };
        // Sequence Accessor
        struct GroupInstrAttribAccessor {
            const typename std::tuple_element_t<35, ValuesTuple>& vec;
            size_t size() const { return vec.size(); }
            GroupInstrAttribRow operator[](size_t i) const { return GroupInstrAttribRow(vec[i]); }
            struct Iterator {
                typename std::tuple_element_t<35, ValuesTuple>::const_iterator it;
                bool operator!=(const Iterator& other) const { return it != other.it; }
                void operator++() { ++it; }
                GroupInstrAttribRow operator*() const { return GroupInstrAttribRow(*it); }
            };
            Iterator begin() const { return {vec.begin()}; }
            Iterator end() const { return {vec.end()}; }
        };
        GroupInstrAttribAccessor GroupInstrAttrib() const { return {std::get<35>(m_values)}; }
        auto Currency() const { return std::get<36>(m_values); }
        struct MarketSegmentGrpRow {
            const typename std::tuple_element_t<37, ValuesTuple>::value_type& m_data;
            MarketSegmentGrpRow(const typename std::tuple_element_t<37, ValuesTuple>::value_type& data) : m_data(data) {}

            auto RoundLot() const { return std::get<0>(m_data); }
            auto LotDivider() const { return std::get<1>(m_data); }
            struct TradingSessionRulesGrpRowView {
                const typename std::tuple_element_t<2, typename std::tuple_element_t<37, ValuesTuple>::value_type>::value_type& m_data;
                TradingSessionRulesGrpRowView(const typename std::tuple_element_t<2, typename std::tuple_element_t<37, ValuesTuple>::value_type>::value_type& data) : m_data(data) {}

                auto TradingSessionID() const { return std::get<0>(m_data); }
                auto TradingSessionSubID() const { return std::get<1>(m_data); }
                auto SecurityTradingStatus() const { return std::get<2>(m_data); }
                auto OrderNote() const { return std::get<3>(m_data); }
            };
            // Sequence: TradingSessionRulesGrp
            struct TradingSessionRulesGrpSequenceView {
                const typename std::tuple_element_t<2, typename std::tuple_element_t<37, ValuesTuple>::value_type>& seq_data;
                size_t size() const { return seq_data.size(); }
                TradingSessionRulesGrpRowView operator[](size_t i) const { return TradingSessionRulesGrpRowView(seq_data[i]); }
                // Iterator support
                struct Iterator {
                    typename std::tuple_element_t<2, typename std::tuple_element_t<37, ValuesTuple>::value_type>::const_iterator it;
                    bool operator!=(const Iterator& other) const { return it != other.it; }
                    void operator++() { ++it; }
                    TradingSessionRulesGrpRowView operator*() const { return TradingSessionRulesGrpRowView(*it); }
                };
                Iterator begin() const { return {seq_data.begin()}; }
                Iterator end() const { return {seq_data.end()}; }
            };
            TradingSessionRulesGrpSequenceView TradingSessionRulesGrp() const { return TradingSessionRulesGrpSequenceView{std::get<2>(m_data)}; }
        };
        // Sequence Accessor
        struct MarketSegmentGrpAccessor {
            const typename std::tuple_element_t<37, ValuesTuple>& vec;
            size_t size() const { return vec.size(); }
            MarketSegmentGrpRow operator[](size_t i) const { return MarketSegmentGrpRow(vec[i]); }
            struct Iterator {
                typename std::tuple_element_t<37, ValuesTuple>::const_iterator it;
                bool operator!=(const Iterator& other) const { return it != other.it; }
                void operator++() { ++it; }
                MarketSegmentGrpRow operator*() const { return MarketSegmentGrpRow(*it); }
            };
            Iterator begin() const { return {vec.begin()}; }
            Iterator end() const { return {vec.end()}; }
        };
        MarketSegmentGrpAccessor MarketSegmentGrp() const { return {std::get<37>(m_values)}; }
        auto SettlCurrency() const { return std::get<38>(m_values); }
        auto PriceType() const { return std::get<39>(m_values); }
        auto StateSecurityID() const { return std::get<40>(m_values); }
        auto EncodedShortSecurityDesc() const { return std::get<41>(m_values); }
        auto MarketCode() const { return std::get<42>(m_values); }
        auto MinPriceIncrement() const { return std::get<43>(m_values); }
        auto MktShareLimit() const { return std::get<44>(m_values); }
        auto MktShareThreshold() const { return std::get<45>(m_values); }
        auto MaxOrdersVolume() const { return std::get<46>(m_values); }
        auto PriceMvmLimit() const { return std::get<47>(m_values); }
        auto FaceValue() const { return std::get<48>(m_values); }
        auto BaseSwapPx() const { return std::get<49>(m_values); }
        auto RepoToPx() const { return std::get<50>(m_values); }
        auto BuyBackPx() const { return std::get<51>(m_values); }
        auto BuyBackDate() const { return std::get<52>(m_values); }
        auto NoSharesIssued() const { return std::get<53>(m_values); }
        auto HighLimit() const { return std::get<54>(m_values); }
        auto LowLimit() const { return std::get<55>(m_values); }
        auto NumOfDaysToMaturity() const { return std::get<56>(m_values); }
    };

    struct f {
        using Meta = Meta_f;
        using ValuesTuple = fast::MessageDecoder<Meta>::ValuesTuple;

        ValuesTuple m_values;

        auto MessageType() const { return std::get<0>(m_values); }
        auto ApplVerID() const { return std::get<1>(m_values); }
        auto BeginString() const { return std::get<2>(m_values); }
        auto SenderCompID() const { return std::get<3>(m_values); }
        auto MsgSeqNum() const { return std::get<4>(m_values); }
        auto SendingTime() const { return std::get<5>(m_values); }
        auto Symbol() const { return std::get<6>(m_values); }
        auto TradingSessionID() const { return std::get<7>(m_values); }
        auto TradingSessionSubID() const { return std::get<8>(m_values); }
        auto SecurityTradingStatus() const { return std::get<9>(m_values); }
        auto AuctionIndicator() const { return std::get<10>(m_values); }
    };

    struct h {
        using Meta = Meta_h;
        using ValuesTuple = fast::MessageDecoder<Meta>::ValuesTuple;

        ValuesTuple m_values;

        auto MessageType() const { return std::get<0>(m_values); }
        auto ApplVerID() const { return std::get<1>(m_values); }
        auto BeginString() const { return std::get<2>(m_values); }
        auto SenderCompID() const { return std::get<3>(m_values); }
        auto MsgSeqNum() const { return std::get<4>(m_values); }
        auto SendingTime() const { return std::get<5>(m_values); }
        auto TradSesStatus() const { return std::get<6>(m_values); }
        auto Text() const { return std::get<7>(m_values); }
        auto TradingSessionID() const { return std::get<8>(m_values); }
    };

    struct _0 {
        using Meta = Meta_0;
        using ValuesTuple = fast::MessageDecoder<Meta>::ValuesTuple;

        ValuesTuple m_values;

        auto MessageType() const { return std::get<0>(m_values); }
        auto BeginString() const { return std::get<1>(m_values); }
        auto SenderCompID() const { return std::get<2>(m_values); }
        auto MsgSeqNum() const { return std::get<3>(m_values); }
        auto SendingTime() const { return std::get<4>(m_values); }
    };

    // Combined Schema
    using AllTemplatesSchema = fast::Schema<
        A,
        _5,
        W_Generic,
        X_Generic,
        W_OLS_FOND,
        W_OLS_CURR,
        W_TLS_FOND,
        W_TLS_CURR,
        X_MSR_FOND,
        X_MSR_CURR,
        X_OLR_FOND,
        X_OLR_CURR,
        X_TLR_FOND,
        X_TLR_CURR,
        d,
        f,
        h,
        _0
    >;
}
