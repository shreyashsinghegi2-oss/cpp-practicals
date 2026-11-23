# Build every practical:  make        Build one:  make practical-03/app        Clean:  make clean
CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic -O2
PRACTICALS := $(sort $(wildcard practical-*))
BINS := $(addsuffix /app,$(PRACTICALS))

all: $(BINS)

define BUILD
$(1)/app: $(1)/main.cpp
	$$(CXX) $$(CXXFLAGS) $$< -o $$@
endef
$(foreach p,$(PRACTICALS),$(eval $(call BUILD,$(p))))

clean:
	rm -f $(BINS) practical-*/finance.csv practical-*/finance_demo.csv practical-*/selftest.csv practical-*/students.csv practical-*/position_demo.txt

.PHONY: all clean
