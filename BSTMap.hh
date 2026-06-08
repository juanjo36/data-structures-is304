#ifndef MAP_HH
#define MAP_HH

#include <iostream>
#include <stdexcept>

template <typename K, typename V>
class Map {
private:
	class Node {
	private:
		K key;
		V val;
		Node* left;
		Node* right;

	public:
		Node() : key(), val(), left(nullptr), right(nullptr) {}
		Node(K a, V b) : key(a), val(b), left(nullptr), right(nullptr) {}

		const K& getKey() const {
			return key;
		}

		const V& getValue() const {
			return val;
		}

		V& getValue() {
			return val;
		}

		void setValue(const V& v) {
			val = v;
		}

		bool hasLeft() const {
			return left != nullptr;
		}

		bool hasRight() const {
			return right != nullptr;
		}

		Node* getLeft() const {
			return left;
		}

		Node* getRight() const {
			return right;
		}

		void setLeft(Node* n) {
			left = n;
		}

		void setRight(Node* n) {
			right = n;
		}
        void setKey(const K& k) {
            key = k;
        }
	};

	Node* root;
	unsigned int sz;

public:
	Map() : root(nullptr), sz(0) {}

	~Map() {
	    destroy(root);
	    root = nullptr;
	    sz = 0;
	}

	unsigned int size() const { return sz; }
	bool empty() const { return root == nullptr; }

	void print() const {
		if (empty()) {
			std::cout << "(empty)" << std::endl;
			return;
		}
		print(root);
	}

	void insert(const K& key, const V& val) {
		if (empty()) {
			root = new Node(key, val);
			sz++;
		} else {
			insert(key, val, root);
		}
	}

	void inOrder() const {
		inOrder(root);
		std::cout << endl;
	}

	void preOrder() const {
		preOrder(root);
		std::cout << endl;
	}

	void postOrder() const {
		postOrder(root);
		std::cout << endl;
	}

	void remove(const K& key) {
		root = remove(key, root);
	}

	bool contains(const K& key) const {
		return contains(key, root);
	}

	V& find(const K& key) const {
		return find(key, root);
	}

	V& operator[](const K& key) {
		return findOrInsert(key, root);
	}

	int height() const {
		return height(root);
	}

	void clear() {
		destroy(root);
		root = nullptr;
		sz = 0;
	}
private:
	int height(Node* n) const {
		if (n == nullptr) return 0;

		int leftHeight = height(n->getLeft());
		int rightHeight = height(n->getRight());

		return 1 + std::max(leftHeight, rightHeight);
	}

	V& findOrInsert(const K& key, Node* n) {
		if (n == nullptr) {
			Node* elem = new Node(key, V());
			root = elem;
			sz++;
			return elem->getValue();
		}

		if (key < n->getKey()) {
			if (n->hasLeft()) {
				return findOrInsert(key, n->getLeft());
			} else {
				Node* elem = new Node(key, V());
				n->setLeft(elem);
				sz++;
				return elem->getValue();
			}
		} else if (n->getKey() < key) {
			if (n->hasRight()) {
				return findOrInsert(key, n->getRight());
			} else {
				Node* elem = new Node(key, V());
				n->setRight(elem);
				sz++;
				return elem->getValue();
			}
		} else {
			return n->getValue();
		}
	}

	V& find(const K& key, Node* n) const {
		if (n == nullptr) {
			throw std::runtime_error("Key not found");
		}

		if (key < n->getKey()) {
			return find(key, n->getLeft());
		} else if (n->getKey() < key) {
			return find(key, n->getRight());
		} else {
			return n->getValue();
		}
	}

	bool contains(const K& key, Node* n) const {
		if (n == nullptr) return false;

		if (key < n->getKey()) {
			return contains(key, n->getLeft());
		} else if (n->getKey() < key) {
			return contains(key, n->getRight());
		} else {
			return true;
		}
		
	}

	Node* remove(const K& key, Node* n) {
		if (n == nullptr) {
			return n;
		}
		if (key < n->getKey()) {
			n->setLeft(remove(key, n->getLeft()));
			return n;
		} else if (n->getKey() < key) {
			n->setRight(remove(key, n->getRight()));
			return n;
		} else {
			if (!n->hasLeft() && !n->hasRight()) {
				delete n;
				sz--;
				return nullptr;
			} else if (!n->hasLeft()) {
				Node* p = n->getRight();
				delete n;
				sz--;
				return p;
			} else if (!n->hasRight()) {
				Node* p = n->getLeft();
				delete n;
				sz--;
				return p;
			} else {
				Node* m = findMin(n->getRight());
				n->setKey(m->getKey());
				n->setValue(m->getValue());
				n->setRight(remove(m->getKey(), n->getRight()));
				return n;
			}
		}
	}

	Node* findMin(Node* n) const {
		if (n == nullptr) return nullptr;
		if (!n->hasLeft()) return n;
		return findMin(n->getLeft());
	}

	Node* findMax(Node* n) const {
		if (n == nullptr) return nullptr;
		if (!n->hasRight()) return n;
		return findMax(n->getRight());
	}

	void inOrder(Node* n) const {
		if (n == nullptr) return;

		inOrder(n->getLeft());
		std::cout << n->getKey() << " ";
		inOrder(n->getRight());
	} 

	void preOrder(Node* n) const {
		if (n == nullptr) return;

		std::cout << n->getKey() << " ";
		preOrder(n->getLeft());
		preOrder(n->getRight());
	}

	void postOrder(Node* n) const {
		if (n == nullptr) return;
		postOrder(n->getLeft());
		postOrder(n->getRight());
		std::cout << n->getKey() << " ";
	}

	void print(Node* n) const {
		if (n == nullptr) return;
		
		print(n->getLeft());
		std::cout << n->getKey() << ": " << n->getValue() << std::endl;
		print(n->getRight());
	}

	void destroy(Node* n) {
	   if (n == nullptr) return;
	   destroy(n->getLeft());
	   destroy(n->getRight());
	   delete n;
	}

	void insert(const K& key, const V& val, Node* n) {
		if (key < n->getKey()) {
			if (n->hasLeft()) {
				insert(key, val, n->getLeft());
			} else {
				Node* elem = new Node(key, val);
				n->setLeft(elem);
				sz++;
			}
		} else if (n->getKey() < key) {
			if (n->hasRight()) {
				insert(key, val, n->getRight());
			} else {
				Node* elem = new Node(key, val);
				n->setRight(elem);
				sz++;
			}
		} else {
			n->setValue(val);
		}
	}

};

#endif