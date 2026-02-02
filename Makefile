#make file for hw4
CXX := g++


GREEN := '\033[0;32m'
NO_COLOR='\033[0m'

SRCDIR := src
OBJDIR := obj
INCDIR := inc
SRCS := $(wildcard $(SRCDIR)/*.cpp)
OBJS := $(patsubst $(SRCDIR)/%.cpp,$(OBJDIR)/%.o,$(SRCS))
DEPS := $(patsubst $(SRCDIR)/%.cpp,$(OBJDIR)/%.d,$(SRCS))

TESTDIR := testcase
OUTPUTDIR := result
VISUALDIR := visualize
LIB_DIR := /usr/local/lib64/


CXXFLAGS := -I $(INCDIR) -std=c++11
LINKFLAGS := -pedantic -fomit-frame-pointer -funroll-all-loops -O3 -g

.PHONY: all clean test1 draw

TARGET = sop

all: $(TARGET)


$(OBJDIR):
	@mkdir $(OBJDIR)

$(TARGET): main.cpp $(OBJS)
	$(CXX) $(CXXFLAGS) $(LINKFLAGS) $^ -o $@

-include $(DEPS)

#these %.o will be run when we use the OBJS, then it will find the src.cpp and use it
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp | $(OBJDIR) Makefile
	$(CXX) $(CXXFLAGS) $(LINKFLAGS) -MMD -c $< -o $@

#=======================================================
#                Test Area
#=======================================================
case0: | $(OUTPUTDIR)
	@./sop $(TESTDIR)/case0.txt $(OUTPUTDIR)/case0.sop
	@python3 checker.py $(TESTDIR)/case0.txt $(OUTPUTDIR)/case0.sop

case1: | $(OUTPUTDIR)
	@./sop $(TESTDIR)/case1.txt $(OUTPUTDIR)/case1.sop
	@python3 checker.py $(TESTDIR)/case1.txt $(OUTPUTDIR)/case1.sop

case2: | $(OUTPUTDIR)
	@./sop $(TESTDIR)/case2.txt $(OUTPUTDIR)/case2.sop
	@python3 checker.py $(TESTDIR)/case2.txt $(OUTPUTDIR)/case2.sop

case3: | $(OUTPUTDIR)
	@timeout 3m ./sop $(TESTDIR)/case3.txt $(OUTPUTDIR)/case3.sop
	@python3 checker.py $(TESTDIR)/case3.txt $(OUTPUTDIR)/case3.sop

case4: | $(OUTPUTDIR)
	@timeout 3m ./sop $(TESTDIR)/case4.txt $(OUTPUTDIR)/case4.sop
	@python3 checker.py $(TESTDIR)/case4.txt $(OUTPUTDIR)/case4.sop

$(OUTPUTDIR):
	@mkdir $(OUTPUTDIR)

clean:
	rm -rf $(TARGET) $(OBJDIR)

314510120_PA1:
	@mkdir 314510120_PA1

tar: | 314510120_PA1
	@cp -r $(SRCDIR) 314510120_PA1
	@cp -r $(INCDIR) 314510120_PA1
	@cp Makefile 314510120_PA1
	@cp main.cpp 314510120_PA1
	@tar -cvf 314510120_PA1.tar 314510120_PA1
