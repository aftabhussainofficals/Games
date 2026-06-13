CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -I stubs
SRC      := ../src

TESTS := test_board test_gamelogic test_gametime test_scoredb test_piecedata test_colors

.PHONY: all clean run

all: $(TESTS)

run: all
	@pass=0; fail=0; \
	for t in $(TESTS); do \
		echo ""; echo "======== $$t ========"; \
		./$$t; \
		if [ $$? -eq 0 ]; then pass=$$((pass+1)); else fail=$$((fail+1)); fi; \
	done; \
	echo ""; echo "======== Summary: $$pass suites passed, $$fail suites failed ========"; \
	[ $$fail -eq 0 ]

# --- individual test binaries ------------------------------------------------

test_board: test_board.cpp $(SRC)/core/Board.cpp $(SRC)/core/Piece.cpp $(SRC)/data/piecedata.cpp $(SRC)/ui/colors.cpp
	$(CXX) $(CXXFLAGS) -o $@ $^

GAME_SRCS := $(SRC)/game/GameLogic.cpp $(SRC)/game/GameTime.cpp $(SRC)/game/Game.cpp \
             $(SRC)/game/GameInput.cpp $(SRC)/game/GameDraw.cpp \
             $(SRC)/ui/tetris.cpp $(SRC)/ui/Menu.cpp $(SRC)/db/ScoreDB.cpp

test_gamelogic: test_gamelogic.cpp $(SRC)/core/Board.cpp $(SRC)/core/Piece.cpp $(SRC)/data/piecedata.cpp $(SRC)/ui/colors.cpp $(GAME_SRCS)
	$(CXX) $(CXXFLAGS) -o $@ $^

test_gametime: test_gametime.cpp $(SRC)/game/GameTime.cpp $(SRC)/ui/colors.cpp $(SRC)/data/piecedata.cpp $(SRC)/ui/tetris.cpp
	$(CXX) $(CXXFLAGS) -o $@ $^

test_scoredb: test_scoredb.cpp $(SRC)/db/ScoreDB.cpp $(SRC)/ui/colors.cpp $(SRC)/data/piecedata.cpp
	$(CXX) $(CXXFLAGS) -o $@ $^

test_piecedata: test_piecedata.cpp $(SRC)/data/piecedata.cpp $(SRC)/ui/colors.cpp
	$(CXX) $(CXXFLAGS) -o $@ $^

test_colors: test_colors.cpp $(SRC)/ui/colors.cpp $(SRC)/data/piecedata.cpp
	$(CXX) $(CXXFLAGS) -o $@ $^

clean:
	rm -f $(TESTS)
