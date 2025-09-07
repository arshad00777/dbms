G1_DIR := g1
G2_DIR := g2

all: g1 g2

# Build Grammar 1
g1: $(G1_DIR)/g1

$(G1_DIR)/g1: $(G1_DIR)/g1.y $(G1_DIR)/g1.l
	bison -d -o $(G1_DIR)/g1.tab.c $(G1_DIR)/g1.y
	flex -o $(G1_DIR)/lex.yy.c $(G1_DIR)/g1.l
	cc -o $(G1_DIR)/g1 $(G1_DIR)/g1.tab.c $(G1_DIR)/lex.yy.c -lfl

# Build Grammar 2 (will be added later)
g2: $(G2_DIR)/g2

$(G2_DIR)/g2: $(G2_DIR)/g2.y $(G2_DIR)/g2.l
	bison -d -o $(G2_DIR)/g2.tab.c $(G2_DIR)/g2.y
	flex -o $(G2_DIR)/lex.yy.c $(G2_DIR)/g2.l
	cc -o $(G2_DIR)/g2 $(G2_DIR)/g2.tab.c $(G2_DIR)/lex.yy.c -lfl

clean:
	rm -f $(G1_DIR)/*.tab.* $(G1_DIR)/lex.yy.c $(G1_DIR)/g1
	rm -f $(G2_DIR)/*.tab.* $(G2_DIR)/lex.yy.c $(G2_DIR)/g2

.PHONY: all g1 g2 clean