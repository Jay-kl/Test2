CXX = g++
CXXFLAGS = -Wall -std=c++14
LIBS = -lcurl

TARGET = eventstudy
SOURCES = \
	EODMarketData.cpp \
	BootstrapEngine_version2.cpp \
	GroupManager.cpp \
	DataLoader.cpp \
	Stock.cpp \
	CurlLoader.cpp \
	Matrix.cpp \
	Market.cpp \
	gnuplot.cpp
OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) $(LIBS) -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJECTS)