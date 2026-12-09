CC=g++ #Name of compiler
FLAGS=-std=c++20 -w #Compiler flags (the -w makes it silent)
# Boost and gnuplot-iostream: Boost comes from Homebrew (use /usr/local on Intel Macs)
BREW=/opt/homebrew
LIBS=-I ../../GNUplot/ -I ${BREW}/include -L ${BREW}/lib -lboost_iostreams

# Executables built by 'make'
TESTS=TestFiniteFunctions TestDistributions PlotMysteryData

#First target in Makefile is default: build everything
all: ${TESTS}

TestFiniteFunctions: TestFiniteFunctions.o FiniteFunctions.o
	${CC} ${FLAGS} TestFiniteFunctions.o FiniteFunctions.o ${LIBS} -o $@

TestDistributions: TestDistributions.o Distributions.o FiniteFunctions.o
	${CC} ${FLAGS} TestDistributions.o Distributions.o FiniteFunctions.o ${LIBS} -o $@

PlotMysteryData: PlotMysteryData.o FiniteFunctions.o
	${CC} ${FLAGS} PlotMysteryData.o FiniteFunctions.o ${LIBS} -o $@

# Object files: compile each .cxx, rebuilding when its header changes
%.o: %.cxx
	${CC} ${FLAGS} ${LIBS} -c $<

TestFiniteFunctions.o: FiniteFunctions.h
FiniteFunctions.o: FiniteFunctions.h
Distributions.o: Distributions.h FiniteFunctions.h
TestDistributions.o: Distributions.h FiniteFunctions.h
PlotMysteryData.o: FiniteFunctions.h

clean: #Remove object files and emacs backups
	@rm -f *.o *~

cleantarget: #Delete the executables
	@rm -f ${TESTS}

.PHONY: all clean cleantarget
