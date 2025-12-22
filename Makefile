# Makefile for Malicious Login Detector (Universal)
# Detects OS to set the right executable extension and flags
ifeq ($(OS),Windows_NT)
    EXT = .exe
    # -include patch.c injects the Windows compatibility fixes automatically
    # -mconsole forces Windows to treat this as a command-line app
    CFLAGS = -mconsole -include patch.c
else
    EXT =
    CFLAGS = 
endif

NORMAL_TARGET   = login_detector$(EXT)
ADVANCED_TARGET = advanced_detector$(EXT)

# Headers and Paths
INCLUDES = -I. -Iintegration \
           -Iintegration/benchmarking \
           -I"modules/1- arrays_linkedlist" \
           -I"modules/2- stack" \
           -I"modules/3- queue" \
           -I"modules/4- searching" \
           -I"modules/5- sorting" \
           -I"modules/6- trees" \
           -I"modules/7- graphs"

# Source Files (Explicit list prevents errors with spaces in paths)
# patch.c is NOT listed here because it is force-included via CFLAGS on Windows
MODULE_FILES = "modules/1- arrays_linkedlist/storage.c" \
               "modules/2- stack/suspicious_stack.c" \
               "modules/3- queue/login_queue.c" \
               "modules/4- searching/blacklist.c" \
               "modules/5- sorting/ranking.c" \
               "modules/6- trees/classification_tree.c" \
               "modules/7- graphs/attack_graph.c" \
               integration/utils.c \
               integration/benchmarking/benchmarking.c

all: normal advanced

normal:
	@echo "--------------------------------------"
	@echo "Building Standard CLI..."
	gcc -g -o $(NORMAL_TARGET) integration/main.c $(MODULE_FILES) $(INCLUDES) $(CFLAGS)
	@echo "SUCCESS! Run ./$(NORMAL_TARGET)"

advanced:
	@echo "--------------------------------------"
	@echo "Building Advanced CLI..."
	gcc -g -o $(ADVANCED_TARGET) integration/advanced_main.c integration/advanced_cli.c $(MODULE_FILES) $(INCLUDES) $(CFLAGS)
	@echo "SUCCESS! Run ./$(ADVANCED_TARGET)"

clean:
	@echo "Cleaning up..."
	-rm -f $(NORMAL_TARGET) $(ADVANCED_TARGET)