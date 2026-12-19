CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -I. -Imodels -Icontrollers -Iviews -Idata -Itests

SRCS := \
	main.cpp \
	models/User.cpp \
	models/Vehicle.cpp \
	models/ParkingPermit.cpp \
	models/PaymentRecord.cpp \
	models/Violation.cpp \
	models/Fine.cpp \
	controllers/AccountController.cpp \
	controllers/GateController.cpp \
	controllers/ViolationController.cpp \
	controllers/FineController.cpp \
	views/AccountView.cpp \
	data/SimulatedGate.cpp \
	data/SimulatedLPRCamera.cpp \
	data/SimulatedPaymentGateway.cpp \
	data/CsvAccountRepository.cpp \
	data/CsvReservationRepository.cpp \
	data/CsvViolationRepository.cpp \
	tests/test_AccountController.cpp \
	tests/test_reservations.cpp \
	tests/Tests.cpp

OBJS   := $(SRCS:.cpp=.o)
TARGET := parking

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

test: $(TARGET)
	./$(TARGET) --test

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all test clean