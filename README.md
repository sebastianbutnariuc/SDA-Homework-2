# Structures

* Satellite information (name + frequency) is stored in a structure for simplicity in subsequent structures.
* There is a tree structure.
* The heap structure has elements of type tree.
* A queue for display (singly linked) contains elements of type tree.

---

# Main

The main function receives as arguments a vector of strings `args = ["./tema2", option, file_in, file_out]`. Input and output files are opened. Using an auxiliary function that determines the chosen option `[-c1 |-c2 |-c3 |-c4 |-c5]` and a switch-case, the program jumps to the corresponding function for that requirement.

---

# Requirement 1

## Heap Creation

* Read the number of satellites (if none, return `NULL`).
* Allocate the heap.
* Read each line, determining frequency and name.

  > For each satellite, allocate memory, then create a tree node containing the satellite.
* To build the tree: extract two elements from the heap, concatenate their names to create a new satellite, create a tree node with this satellite, link the new node to the extracted nodes (`new_node->left = smaller_node; new_node->right = larger_node`). Then insert this node into the heap (it already has its children), forming the tree.
* Repeat while there are at least two elements to extract. Finally, the heap contains one element, which is the desired tree. Free memory, display the tree, and return it.

---

# Requirement 2

* Create the tree using the function from requirement 1.
* Read input line by line.
* For each line, traverse bit by bit: if 0, go left; if 1, go right. Check if a leaf is reached.
* When reaching a leaf, print the satellite and reset the search from the root.

---

# Requirement 3

* Create the tree as in requirement 1.
* Read input line by line.
* While not at a leaf, search for the satellite name as a substring, first in the left child, then in the right, ensuring no confusion (e.g., 1 vs 10 or 11). For example, if searching for `R1`, check that the next character after its length is not a digit to avoid matching `R10`.
* Depending on which child contains the substring, move left (print 0) or right (print 1) until reaching a leaf.

---

# Requirement 4

* Create the tree.
* Read input line by line and add satellites to a queue whose parent is searched for.
* Traverse the queue, searching for the common parent between the current satellite and the previously found parent.
* To find the parent, implement a recursive function `CautaParinte` inspired by the Lowest Common Ancestor (LCA) function. Initially, return the root if the tree is empty or if one of the nodes is the root (meaning the parent for one of them is found). Search left, then right. If the same value is found in both, return the root (common parent); otherwise return left or right depending on which subtree contains the common parent.

---

# Requirement 5

* Declared two new types: a multiway tree, which has satellite information and `left` (for children), `right` (for siblings); a list of multiway trees with fields: origin (node in the original tree), multiway tree root, and pointer to the next cell.
* Create the tree normally.
* Create the multiway tree list:

  > For each multiway tree, read its root and create it in `t`. Read the number of parents; for each parent, find it in the root and add its children. Then add the multiway tree to the list along with its origin.
* Calculate distance:

  > If nodes are in the same multiway tree, sum their levels in that tree; otherwise (cases in the statement), sum `[level_origin or level_origin + level_in_multi + 1 (from multiway tree root)]` for each node.
* IMPORTANT! Levels are calculated from the smallest common parent node. For this, three helper functions are introduced (see below).

---

## Functions

* `createNod`, `addChild`, and `freeTree` are from course material.
* `findNode` is implemented by me: returns the node if found, otherwise recursively searches children and siblings.
* `freeListPlusTree` frees the list of multiway trees along with the trees it contains.
* `level_in_original` calculates the level of a node in the original (binary) tree.
* `level_in_multi` calculates the level of a node in a multiway tree.
* `lookForNode` searches for a node (known not to be in the original tree) in the multiway trees list and returns the list element containing the multiway tree root where the node is found.

  > Traverse the list and use `findNode`.
* `getLCAbinar` finds the Lowest Common Ancestor (LCA) in the original tree: recursively search left and right until the parent of both nodes is found.
* `getLCAmulti` finds the LCA in a multiway tree: similarly, search children and siblings until a node is found whose children include both `node1` and `node2`.
* `getLCA` returns the common root via parameter, since it can be in the original tree or multiway tree (multiple cases in the code are commented).
* For `getLCAbinar`, `getLCAmulti`, and `getLCA`, I used ChatGPT. I derived the distance calculation idea myself and knew LCA was needed, but was stuck due to the complexity (binary tree + multiway trees connected to original).

---

# Other Functions

* Satellite creation allocates memory and sets fields.
* Satellite freeing.

---

## Heap

* Comparison function for heap: compares by frequency; if equal, compares lexicographically by name.
* Heap initialization function is taken from lab support.
* Heap insertion function is implemented according to course pseudocode and explanations.
* Heap extraction function is implemented according to course pseudocode.
* Heap freeing function is taken from lab support.

---

## Tree

* Node creation allocates a node, fills information, and sets children to `NULL`.
* Tree display is level-order, using a queue similar to breadth-first traversal. Level transitions are marked by adding empty elements to the queue. To avoid trailing spaces, move the file pointer one position back before starting a new level.
* Searching for a satellite by name in the tree: returns the node or `NULL` if not found.

---

## Queue

* Functions for initialization, insertion, extraction, and freeing.

---

## Satellite

* Creation and freeing.
