#pragma once
#include "../DSP/RigParameters.h"
#include <array>

namespace srvBrowser {
// Presentation metadata, keyed to permanent original factory IDs. A revision
// inherits metadata from its explicit source. New originals require their own
// entry; unknown programs must never be guessed to belong to Clapton or SRV.
enum Artist { StevieRayVaughan, EricClapton, JimiHendrix, UnknownArtist };
enum FactoryGroup { OriginalLive, AlternateRig, CircuitRig, ResearchedSong,
                    MeasuredReference, ClaptonEra, HendrixEra, UnknownGroup };
struct FactoryMetadata {
    int stableId;
    Artist artist;
    FactoryGroup group;
    int localIndex;
};
inline constexpr FactoryMetadata unknownFactory{-1,UnknownArtist,UnknownGroup,-1};
inline constexpr std::array<FactoryMetadata,112> originalFactoryMetadata{{
    {0,StevieRayVaughan,OriginalLive,0}, // original slot 0
    {1,StevieRayVaughan,OriginalLive,1}, // original slot 1
    {2,StevieRayVaughan,OriginalLive,2}, // original slot 2
    {3,StevieRayVaughan,OriginalLive,3}, // original slot 3
    {4,StevieRayVaughan,OriginalLive,4}, // original slot 4
    {5,StevieRayVaughan,OriginalLive,5}, // original slot 5
    {6,StevieRayVaughan,OriginalLive,6}, // original slot 6
    {7,StevieRayVaughan,OriginalLive,7}, // original slot 7
    {8,StevieRayVaughan,OriginalLive,8}, // original slot 8
    {9,StevieRayVaughan,OriginalLive,9}, // original slot 9
    {10,StevieRayVaughan,OriginalLive,10}, // original slot 10
    {11,StevieRayVaughan,OriginalLive,11}, // original slot 11
    {12,StevieRayVaughan,OriginalLive,12}, // original slot 12
    {13,StevieRayVaughan,OriginalLive,13}, // original slot 13
    {14,StevieRayVaughan,OriginalLive,14}, // original slot 14
    {15,StevieRayVaughan,OriginalLive,15}, // original slot 15
    {16,StevieRayVaughan,OriginalLive,16}, // original slot 16
    {17,StevieRayVaughan,OriginalLive,17}, // original slot 17
    {18,StevieRayVaughan,OriginalLive,18}, // original slot 18
    {19,StevieRayVaughan,OriginalLive,19}, // original slot 19
    {20,StevieRayVaughan,OriginalLive,20}, // original slot 20
    {21,StevieRayVaughan,OriginalLive,21}, // original slot 21
    {22,StevieRayVaughan,OriginalLive,22}, // original slot 22
    {23,StevieRayVaughan,OriginalLive,23}, // original slot 23
    {24,StevieRayVaughan,OriginalLive,24}, // original slot 24
    {25,StevieRayVaughan,OriginalLive,25}, // original slot 25
    {26,StevieRayVaughan,OriginalLive,26}, // original slot 26
    {27,StevieRayVaughan,OriginalLive,27}, // original slot 27
    {28,StevieRayVaughan,OriginalLive,28}, // original slot 28
    {29,StevieRayVaughan,OriginalLive,29}, // original slot 29
    {30,StevieRayVaughan,OriginalLive,30}, // original slot 30
    {31,StevieRayVaughan,OriginalLive,31}, // original slot 31
    {32,StevieRayVaughan,AlternateRig,0}, // original slot 32
    {33,StevieRayVaughan,AlternateRig,1}, // original slot 33
    {34,StevieRayVaughan,AlternateRig,2}, // original slot 34
    {35,StevieRayVaughan,AlternateRig,3}, // original slot 35
    {36,StevieRayVaughan,AlternateRig,4}, // original slot 36
    {37,StevieRayVaughan,AlternateRig,5}, // original slot 37
    {38,StevieRayVaughan,AlternateRig,6}, // original slot 38
    {39,StevieRayVaughan,AlternateRig,7}, // original slot 39
    {40,StevieRayVaughan,AlternateRig,8}, // original slot 40
    {41,StevieRayVaughan,AlternateRig,9}, // original slot 41
    {43,StevieRayVaughan,AlternateRig,10}, // original slot 42
    {44,StevieRayVaughan,CircuitRig,0}, // original slot 43
    {45,StevieRayVaughan,CircuitRig,1}, // original slot 44
    {46,StevieRayVaughan,CircuitRig,2}, // original slot 45
    {47,StevieRayVaughan,CircuitRig,3}, // original slot 46
    {48,StevieRayVaughan,CircuitRig,4}, // original slot 47
    {49,StevieRayVaughan,CircuitRig,5}, // original slot 48
    {50,StevieRayVaughan,ResearchedSong,0}, // original slot 49
    {51,StevieRayVaughan,ResearchedSong,1}, // original slot 50
    {52,StevieRayVaughan,ResearchedSong,2}, // original slot 51
    {53,StevieRayVaughan,ResearchedSong,3}, // original slot 52
    {54,StevieRayVaughan,ResearchedSong,4}, // original slot 53
    {55,StevieRayVaughan,ResearchedSong,5}, // original slot 54
    {56,StevieRayVaughan,ResearchedSong,6}, // original slot 55
    {57,StevieRayVaughan,ResearchedSong,7}, // original slot 56
    {58,StevieRayVaughan,ResearchedSong,8}, // original slot 57
    {59,StevieRayVaughan,ResearchedSong,9}, // original slot 58
    {60,StevieRayVaughan,ResearchedSong,10}, // original slot 59
    {61,StevieRayVaughan,ResearchedSong,11}, // original slot 60
    {62,StevieRayVaughan,ResearchedSong,12}, // original slot 61
    {63,StevieRayVaughan,ResearchedSong,13}, // original slot 62
    {64,StevieRayVaughan,ResearchedSong,14}, // original slot 63
    {65,StevieRayVaughan,ResearchedSong,15}, // original slot 64
    {66,StevieRayVaughan,ResearchedSong,16}, // original slot 65
    {67,StevieRayVaughan,ResearchedSong,17}, // original slot 66
    {68,StevieRayVaughan,ResearchedSong,18}, // original slot 67
    {69,StevieRayVaughan,ResearchedSong,19}, // original slot 68
    {70,StevieRayVaughan,ResearchedSong,20}, // original slot 69
    {71,StevieRayVaughan,ResearchedSong,21}, // original slot 70
    {72,StevieRayVaughan,ResearchedSong,22}, // original slot 71
    {73,StevieRayVaughan,ResearchedSong,23}, // original slot 72
    {74,StevieRayVaughan,ResearchedSong,24}, // original slot 73
    {75,StevieRayVaughan,ResearchedSong,25}, // original slot 74
    {76,StevieRayVaughan,MeasuredReference,0}, // original slot 75
    {77,StevieRayVaughan,MeasuredReference,1}, // original slot 76
    {78,EricClapton,ClaptonEra,0}, // original slot 77
    {79,EricClapton,ClaptonEra,1}, // original slot 78
    {80,EricClapton,ClaptonEra,2}, // original slot 79
    {81,EricClapton,ClaptonEra,3}, // original slot 80
    {82,EricClapton,ClaptonEra,4}, // original slot 81
    {83,EricClapton,ClaptonEra,5}, // original slot 82
    {84,EricClapton,ClaptonEra,6}, // original slot 83
    {85,EricClapton,ClaptonEra,7}, // original slot 84
    {86,EricClapton,ClaptonEra,8}, // original slot 85
    {87,EricClapton,ClaptonEra,9}, // original slot 86
    {88,EricClapton,ClaptonEra,10}, // original slot 87
    {89,EricClapton,ClaptonEra,11}, // original slot 88
    {90,EricClapton,ClaptonEra,12}, // original slot 89
    {91,EricClapton,ClaptonEra,13}, // original slot 90
    {92,EricClapton,ClaptonEra,14}, // original slot 91
    {93,EricClapton,ClaptonEra,15}, // original slot 92
    {94,EricClapton,ClaptonEra,16}, // original slot 93
    {95,EricClapton,ClaptonEra,17}, // original slot 94
    {96,EricClapton,ClaptonEra,18}, // original slot 95
    {97,EricClapton,ClaptonEra,19}, // original slot 96
    {98,EricClapton,ClaptonEra,20}, // original slot 97
    {99,EricClapton,ClaptonEra,21}, // original slot 98
    {100,EricClapton,ClaptonEra,22}, // original slot 99
    {101,EricClapton,ClaptonEra,23}, // original slot 100
    {102,EricClapton,ClaptonEra,24}, // original slot 101
    {103,EricClapton,ClaptonEra,25}, // original slot 102
    {104,EricClapton,ClaptonEra,26}, // original slot 103
    {105,EricClapton,ClaptonEra,27}, // original slot 104
    {106,EricClapton,ClaptonEra,28}, // original slot 105
    {107,EricClapton,ClaptonEra,29}, // original slot 106
    {108,EricClapton,ClaptonEra,30}, // original slot 107
    {109,EricClapton,ClaptonEra,31}, // original slot 108
    {110,EricClapton,ClaptonEra,32}, // original slot 109
    {111,EricClapton,ClaptonEra,33}, // original slot 110
    {112,EricClapton,ClaptonEra,34}, // original slot 111
}};
inline constexpr std::array<FactoryMetadata,25> hendrixFactoryMetadata{{
    {133,JimiHendrix,HendrixEra,0},
    {134,JimiHendrix,HendrixEra,1},
    {135,JimiHendrix,HendrixEra,2},
    {136,JimiHendrix,HendrixEra,3},
    {137,JimiHendrix,HendrixEra,4},
    {138,JimiHendrix,HendrixEra,5},
    {139,JimiHendrix,HendrixEra,6},
    {140,JimiHendrix,HendrixEra,7},
    {141,JimiHendrix,HendrixEra,8},
    {142,JimiHendrix,HendrixEra,9},
    {143,JimiHendrix,HendrixEra,10},
    {144,JimiHendrix,HendrixEra,11},
    {145,JimiHendrix,HendrixEra,12},
    {146,JimiHendrix,HendrixEra,13},
    {147,JimiHendrix,HendrixEra,14},
    {148,JimiHendrix,HendrixEra,15},
    {149,JimiHendrix,HendrixEra,16},
    {150,JimiHendrix,HendrixEra,17},
    {151,JimiHendrix,HendrixEra,18},
    {152,JimiHendrix,HendrixEra,19},
    {153,JimiHendrix,HendrixEra,20},
    {154,JimiHendrix,HendrixEra,21},
    {155,JimiHendrix,HendrixEra,22},
    {156,JimiHendrix,HendrixEra,23},
    {157,JimiHendrix,HendrixEra,24},
}};
inline constexpr FactoryMetadata metadataForStableId(int stableId) noexcept {
    for(const auto& record:originalFactoryMetadata)
        if(record.stableId==stableId)return record;
    for(const auto& record:hendrixFactoryMetadata)if(record.stableId==stableId)return record;
    return unknownFactory;
}
inline FactoryMetadata factoryMetadata(int programIndex) noexcept {
    if(programIndex<0||programIndex>=srv::programCount())return unknownFactory;
    return metadataForStableId(srv::stableProgramId(srv::programSource(programIndex)));
}
}
