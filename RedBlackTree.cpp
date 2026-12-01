#include "RedBlackTree.h"

#include <stdexcept>
#include <utility>

RedBlackTree::RedBlackTree() = default;

RedBlackTree::RedBlackTree(int value)
{
    Insert(value);
}

RedBlackTree::RedBlackTree(const RedBlackTree &other)
    : numItems(other.numItems), root(CloneSubtree(other.root, nullptr)) {}

RedBlackTree::~RedBlackTree() { DeleteSubtree(root); }

void RedBlackTree::DeleteSubtree(RBTNode *node) {
  if (node == nullptr) {
    return;
  }

  DeleteSubtree(node->left);
  DeleteSubtree(node->right);
  delete node;
}

RedBlackTree &RedBlackTree::operator=(const RedBlackTree &other) {
  if (this == &other) {
    return *this;
  }

  RedBlackTree copy(other);
  std::swap(root, copy.root);
  std::swap(numItems, copy.numItems);
  return *this;
}

RBTNode *RedBlackTree::CloneSubtree(const RBTNode *n, RBTNode *parent)
{
    if (n == nullptr)
    {
        return nullptr;
    }

    // keep copies independent.
    RBTNode *copy = new RBTNode{n->value, n->color};
    copy->parent = parent;
    copy->left = CloneSubtree(n->left, copy);
    copy->right = CloneSubtree(n->right, copy);
    return copy;
}

void RedBlackTree::Insert(int value)
{
    // speed test: insert took about 0-1 microseconds per call.
    // the root must be black.
    if (root == nullptr)
    {
        root = new RBTNode{value, COLOR_BLACK};
        ++numItems;
        return;
    }

    RBTNode *parent = nullptr;
    RBTNode *current = root;
    while (current != nullptr)
    {
        parent = current;
        if (value == current->value)
        {
            throw std::invalid_argument("duplicates are not allowed");
        }
        current = value < current->value ? current->left : current->right;
    }

    RBTNode *node = new RBTNode{value, COLOR_RED};
    node->parent = parent;
    if (value < parent->value)
    {
        parent->left = node;
    }
    else
    {
        parent->right = node;
    }
    ++numItems;
    FixInsert(node);
}

void RedBlackTree::Remove(int value)
{
    // speed test: remove took about 1-19 microseconds per call.
    RBTNode *target = root;
    while (target != nullptr && target->value != value)
    {
        target = value < target->value ? target->left : target->right;
    }
    if (target == nullptr)
    {
        throw std::out_of_range("Node does not exist");
    }

    auto replace = [this](RBTNode *oldNode, RBTNode *newNode)
    {
        if (oldNode->parent == nullptr)
            root = newNode;
        else if (oldNode == oldNode->parent->left)
            oldNode->parent->left = newNode;
        else
            oldNode->parent->right = newNode;
        if (newNode != nullptr)
            newNode->parent = oldNode->parent;
    };

    RBTNode *removed = target;
    RBTNode *replacement = nullptr;
    RBTNode *replacementParent = nullptr;
    bool replacementIsLeft = false;
    int removedColor = removed->color;

    if (target->left == nullptr || target->right == nullptr)
    {
        replacement = target->left != nullptr ? target->left : target->right;
        replacementParent = target->parent;
        replacementIsLeft = replacementParent != nullptr && target == replacementParent->left;
        replace(target, replacement);
    }
    else
    {
        removed = target->right;
        while (removed->left != nullptr)
            removed = removed->left;
        removedColor = removed->color;
        replacement = removed->right;

        if (removed->parent == target)
        {
            replacementParent = removed;
            replacementIsLeft = false;
        }
        else
        {
            replacementParent = removed->parent;
            replacementIsLeft = true;
            replace(removed, replacement);
            removed->right = target->right;
            removed->right->parent = removed;
        }

        replace(target, removed); 
        removed->left = target->left;
        removed->left->parent = removed;
        removed->color = target->color;
    }

    delete target;
    --numItems;
    if (removedColor == COLOR_BLACK)
        FixDelete(replacement, replacementParent, replacementIsLeft);
}

void RedBlackTree::FixDelete(RBTNode *node, RBTNode *parent, bool isLeft)
{
    auto colorOf = [](const RBTNode *n) { return n == nullptr ? COLOR_BLACK : n->color; };

    while (node != root && colorOf(node) == COLOR_BLACK)
    {
        if (parent == nullptr)
            break;

        if (isLeft)
        {
            RBTNode *sibling = parent->right;
            if (colorOf(sibling) == COLOR_RED)
            {
                sibling->color = COLOR_BLACK;
                parent->color = COLOR_RED;
                RotateLeft(parent);
                sibling = parent->right;
            }
            if (colorOf(sibling == nullptr ? nullptr : sibling->left) == COLOR_BLACK &&
                colorOf(sibling == nullptr ? nullptr : sibling->right) == COLOR_BLACK)
            {
                if (sibling != nullptr)
                    sibling->color = COLOR_RED;
                node = parent;
                parent = node->parent;
                isLeft = parent != nullptr && node == parent->left;
            }
            else
            {
                if (colorOf(sibling->right) == COLOR_BLACK)
                {
                    sibling->left->color = COLOR_BLACK;
                    sibling->color = COLOR_RED;
                    RotateRight(sibling);
                    sibling = parent->right;
                }
                sibling->color = parent->color;
                parent->color = COLOR_BLACK;
                sibling->right->color = COLOR_BLACK;
                RotateLeft(parent);
                node = root;
            }
        }
        else
        {
            RBTNode *sibling = parent->left;
            if (colorOf(sibling) == COLOR_RED)
            {
                sibling->color = COLOR_BLACK;
                parent->color = COLOR_RED;
                RotateRight(parent);
                sibling = parent->left;
            }
            if (colorOf(sibling == nullptr ? nullptr : sibling->left) == COLOR_BLACK &&
                colorOf(sibling == nullptr ? nullptr : sibling->right) == COLOR_BLACK)
            {
                if (sibling != nullptr)
                    sibling->color = COLOR_RED;
                node = parent;
                parent = node->parent;
                isLeft = parent != nullptr && node == parent->left;
            }
            else
            {
                if (colorOf(sibling->left) == COLOR_BLACK)
                {
                    sibling->right->color = COLOR_BLACK;
                    sibling->color = COLOR_RED;
                    RotateLeft(sibling);
                    sibling = parent->left;
                }
                sibling->color = parent->color;
                parent->color = COLOR_BLACK;
                sibling->left->color = COLOR_BLACK;
                RotateRight(parent);
                node = root;
            }
        }
    }
    if (node != nullptr)
        node->color = COLOR_BLACK;
}

bool RedBlackTree::Contains(int value) const
{
    const RBTNode *current = root;
    while (current != nullptr)
    {
        if (value == current->value)
        {
            return true;
        }
        current = value < current->value ? current->left : current->right;
    }
    return false;
}

int RedBlackTree::GetMin() const
{
    if (root == nullptr)
    {
        throw std::out_of_range("Cannot get the minimum of an empty tree");
    }

    const RBTNode *current = root;
    while (current->left != nullptr)
    {
        current = current->left;
    }
    return current->value;
}

int RedBlackTree::GetMax() const
{
    if (root == nullptr)
    {
        throw std::out_of_range("Cannot get the maximum of an empty tree");
    }

    const RBTNode *current = root;
    while (current->right != nullptr)
    {
        current = current->right;
    }
    return current->value;
}

unsigned long long int RedBlackTree::Size() const
{
    return numItems;
}

void RedBlackTree::RotateLeft(RBTNode *n)
{
    RBTNode *pivot = n->right;
    n->right = pivot->left;
    if (pivot->left != nullptr)
    {
        pivot->left->parent = n;
    }

    pivot->parent = n->parent;
    if (n->parent == nullptr)
    {
        root = pivot;
    }
    else if (n == n->parent->left)
    {
        n->parent->left = pivot;
    }
    else
    {
        n->parent->right = pivot;
    }

    pivot->left = n;
    n->parent = pivot;
}

void RedBlackTree::RotateRight(RBTNode *n)
{
    RBTNode *pivot = n->left;
    n->left = pivot->right;
    if (pivot->right != nullptr)
    {
        pivot->right->parent = n;
    }

    pivot->parent = n->parent;
    if (n->parent == nullptr)
    {
        root = pivot;
    }
    else if (n == n->parent->left)
    {
        n->parent->left = pivot;
    }
    else
    {
        n->parent->right = pivot;
    }

    pivot->right = n;
    n->parent = pivot;
}

void RedBlackTree::FixInsert(RBTNode *n)
{
    while (n->parent != nullptr && n->parent->color == COLOR_RED)
    {
        RBTNode *grandparent = n->parent->parent;
        if (n->parent == grandparent->left)
        {
            RBTNode *uncle = grandparent->right;
            if (uncle != nullptr && uncle->color == COLOR_RED)
            {
                // move the red conflict upward.
                n->parent->color = COLOR_BLACK;
                uncle->color = COLOR_BLACK;
                grandparent->color = COLOR_RED;
                n = grandparent;
            }
            else
            {
                if (n == n->parent->right)
                {
                    // convert left-right to left-left.
                    n = n->parent;
                    RotateLeft(n);
                }
                n->parent->color = COLOR_BLACK;
                grandparent->color = COLOR_RED;
                RotateRight(grandparent);
            }
        }
        else
        {
            RBTNode *uncle = grandparent->left;
            if (uncle != nullptr && uncle->color == COLOR_RED)
            {
                n->parent->color = COLOR_BLACK;
                uncle->color = COLOR_BLACK;
                grandparent->color = COLOR_RED;
                n = grandparent;
            }
            else
            {
                if (n == n->parent->left)
                {
                    // convert right-left to right-right.
                    n = n->parent;
                    RotateRight(n);
                }
                n->parent->color = COLOR_BLACK;
                grandparent->color = COLOR_RED;
                RotateLeft(grandparent);
            }
        }
    }

    // keep the root black after recoloring.
    root->color = COLOR_BLACK;
}

std::string RedBlackTree::ToInfixString(RBTNode *n) const
{
    if (n == nullptr)
    {
        return "";
    }

    const char color = n->color == COLOR_RED ? 'R' : 'B';
    return ToInfixString(n->left) + " " + color +
           std::to_string(n->value) + " " + ToInfixString(n->right);
}

std::string RedBlackTree::ToPrefixString(RBTNode *n) const
{
    if (n == nullptr)
    {
        return "";
    }

    const char color = n->color == COLOR_RED ? 'R' : 'B';
    return std::string(" ") + color + std::to_string(n->value) + " " +
           ToPrefixString(n->left) + ToPrefixString(n->right);
}

std::string RedBlackTree::ToPostfixString(RBTNode *n) const
{
    if (n == nullptr)
    {
        return "";
    }

    const char color = n->color == COLOR_RED ? 'R' : 'B';
    return ToPostfixString(n->left) + ToPostfixString(n->right) +
           " " + color + std::to_string(n->value) + " ";
}
