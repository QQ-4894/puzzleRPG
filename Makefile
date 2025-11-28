OBJS = main.o party.o battle.o gems.o utils.o calc.o element.o
CC = gcc
CFLAGS = -Iinclude

puzmon: $(OBJS)
	$(CC) $(OBJS) -o puzmon

main.o: src/main.c include/party.h include/battle.h include/gems.h include/utils.h include/calc.h
	$(CC) $(CFLAGS) -c src/main.c

party.o: src/party.c include/party.h include/battle.h
	$(CC) $(CFLAGS) -c src/party.c

battle.o: src/battle.c include/battle.h include/party.h include/utils.h include/gems.h
	$(CC) $(CFLAGS) -c src/battle.c

gems.o: src/gems.c include/gems.h include/utils.h include/battle.h
	$(CC) $(CFLAGS) -c src/gems.c

utils.o: src/utils.c include/utils.h include/battle.h include/element.h
	$(CC) $(CFLAGS) -c src/utils.c

calc.o: src/calc.c include/utils.h include/battle.h include/party.h include/gems.h include/calc.h
	$(CC) $(CFLAGS) -c src/calc.c

element.o: src/element.c include/element.h
	$(CC) $(CFLAGS) -c src/element.c

run: puzmon
	./puzmon ミサキ