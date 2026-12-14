CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic

OBJ = main.o Carrinho.o CarrinhoComum.o CarrinhoPremium.o

carrinho: $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJ)

%.o: %.cpp *.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: carrinho
	./carrinho

clean:
	rm -f $(OBJ) carrinho
