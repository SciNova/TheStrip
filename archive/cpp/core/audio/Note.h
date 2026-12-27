#pragma once

class Note {
public:
	static constexpr int NONE = 0;
	static constexpr int C0 = 1;
	static constexpr int C_0 = 2;
	static constexpr int D0 = 3;
	static constexpr int D_0 = 4;
	static constexpr int E0 = 5;
	static constexpr int F0 = 6;
	static constexpr int F_0 = 7;
	static constexpr int G0 = 8;
	static constexpr int G_0 = 9;
	static constexpr int A0 = 10;
	static constexpr int A_0 = 11;
	static constexpr int B0 = 12;
	static constexpr int C1 = 13;
	static constexpr int C_1 = 14;
	static constexpr int D1 = 15;
	static constexpr int D_1 = 16;
	static constexpr int E1 = 17;
	static constexpr int F1 = 18;
	static constexpr int F_1 = 19;
	static constexpr int G1 = 20;
	static constexpr int G_1 = 21;
	static constexpr int A1 = 22;
	static constexpr int A_1 = 23;
	static constexpr int B1 = 24;
	static constexpr int C2 = 25;
	static constexpr int C_2 = 26;
	static constexpr int D2 = 27;
	static constexpr int D_2 = 28;
	static constexpr int E2 = 29;
	static constexpr int F2 = 30;
	static constexpr int F_2 = 31;
	static constexpr int G2 = 32;
	static constexpr int G_2 = 33;
	static constexpr int A2 = 34;
	static constexpr int A_2 = 35;
	static constexpr int B2 = 36;
	static constexpr int C3 = 37;
	static constexpr int C_3 = 38;
	static constexpr int D3 = 39;
	static constexpr int D_3 = 40;
	static constexpr int E3 = 41;
	static constexpr int F3 = 42;
	static constexpr int F_3 = 43;
	static constexpr int G3 = 44;
	static constexpr int G_3 = 45;
	static constexpr int A3 = 46;
	static constexpr int A_3 = 47;
	static constexpr int B3 = 48;
	static constexpr int C4 = 49;
	static constexpr int C_4 = 50;
	static constexpr int D4 = 51;
	static constexpr int D_4 = 52;
	static constexpr int E4 = 53;
	static constexpr int F4 = 54;
	static constexpr int F_4 = 55;
	static constexpr int G4 = 56;
	static constexpr int G_4 = 57;
	static constexpr int A4 = 58;
	static constexpr int A_4 = 59;
	static constexpr int B4 = 60;
	static constexpr int C5 = 61;
	static constexpr int C_5 = 62;
	static constexpr int D5 = 63;
	static constexpr int D_5 = 64;
	static constexpr int E5 = 65;
	static constexpr int F5 = 66;
	static constexpr int F_5 = 67;
	static constexpr int G5 = 68;
	static constexpr int G_5 = 69;
	static constexpr int A5 = 70;
	static constexpr int A_5 = 71;
	static constexpr int B5 = 72;
	static constexpr int C6 = 73;
	static constexpr int C_6 = 74;
	static constexpr int D6 = 75;
	static constexpr int D_6 = 76;
	static constexpr int E6 = 77;
	static constexpr int F6 = 78;
	static constexpr int F_6 = 79;
	static constexpr int G6 = 80;
	static constexpr int G_6 = 81;
	static constexpr int A6 = 82;
	static constexpr int A_6 = 83;
	static constexpr int B6 = 84;
	static constexpr int C7 = 85;
	static constexpr int C_7 = 86;
	static constexpr int D7 = 87;
	static constexpr int D_7 = 88;
	static constexpr int E7 = 89;
	static constexpr int F7 = 90;
	static constexpr int F_7 = 91;
	static constexpr int G7 = 92;
	static constexpr int G_7 = 93;
	static constexpr int A7 = 94;
	static constexpr int A_7 = 95;
	static constexpr int B7 = 96;
	static constexpr int C8 = 97;
	static constexpr int C_8 = 98;
	static constexpr int D8 = 99;
	static constexpr int D_8 = 100;
	static constexpr int E8 = 101;
	static constexpr int F8 = 102;
	static constexpr int F_8 = 103;
	static constexpr int G8 = 104;
	static constexpr int G_8 = 105;
	static constexpr int A8 = 106;
	static constexpr int A_8 = 107;
	static constexpr int B8 = 108;

	static float frequency(int note);
	static int value(int note, int octave);
};

class Scale {
public:
	static constexpr int MAJOR[] = {
		Note::C4,
		Note::D4,
		Note::E4,
		Note::F4,
		Note::G4,
		Note::A4,
		Note::B4,
		Note::C5,
		Note::D5,
		Note::E5,
		Note::F5,
		Note::G5,
		Note::A5,
		Note::B5,
		Note::C6,
	};
	static constexpr int MINOR[] = {
		Note::C4,
		Note::D4,
		Note::D_4,
		Note::F4,
		Note::G4,
		Note::G_4,
		Note::A_4,
		Note::C5,
		Note::D5,
		Note::D_5,
		Note::F5,
		Note::G5,
		Note::G_5,
		Note::A_5,
		Note::C6,
	};
	static constexpr int ARABIC[] = {
		Note::C4,
		Note::C_4,
		Note::E4,
		Note::F4,
		Note::G4,
		Note::G_4,
		Note::B4,
		Note::C5,
		Note::C_5,
		Note::E5,
		Note::F5,
		Note::G5,
		Note::G_5,
		Note::B5,
		Note::C6,
	};
	static constexpr int CHINESE[] = {
		Note::C4,
		Note::D4,
		Note::E4,
		Note::G4,
		Note::A4,
		Note::C5,
		Note::D5,
		Note::E5,
		Note::G5,
		Note::A5,
		Note::C6,
	};
	static constexpr int SCARY[] = {
		Note::C4,
		Note::E4,
		Note::G_4,
		Note::C5,
		Note::E5,
		Note::G_5,
		Note::C6,
	};
};