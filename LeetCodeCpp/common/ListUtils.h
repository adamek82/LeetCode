#pragma once
#include "ListNode.h"
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

class ListUtils {
public:
    template <typename T>
    static ListNode<T>* createLinkedList(const std::vector<T>& values);

    template <typename T>
    static std::vector<T> toVector(ListNode<T>* head);

    template <typename T>
    static std::string toString(ListNode<T>* head);

    template <typename T>
    static void freeList(ListNode<T>* head);

    template <typename T>
    static ListNode<T>* createLinkedListWithCycle(const std::vector<T>& values, int pos);

    template <typename T>
    static ListNode<T> *createLinkedListWithRandom(const std::vector<std::pair<T, std::optional<int>>> &nodes);

    template <typename T>
    static bool compareListsWithRandom(ListNode<T> *list1, ListNode<T> *list2);

    template <typename T>
    struct ListDeleter {
        void operator()(ListNode<T>* node) const
        {
            freeList<T>(node);
        }
    };

    template <typename T>
    using UniqueList = std::unique_ptr<ListNode<T>, ListDeleter<T>>;

    template <typename T>
    static UniqueList<T> makeUniqueList(const std::vector<T>& values)
    {
        return UniqueList<T>(createLinkedList<T>(values));
    }

    template <typename T>
    static UniqueList<T> makeUniqueListWithCycle(const std::vector<T>& values, int pos)
    {
        return UniqueList<T>(createLinkedListWithCycle<T>(values, pos));
    }

    template <typename T>
    static UniqueList<T> makeUniqueListWithRandom(
        const std::vector<std::pair<T, std::optional<int>>>& nodes)
    {
        return UniqueList<T>(createLinkedListWithRandom<T>(nodes));
    }

    // Use after an in-place linked-list algorithm returns a possibly different head.
    // Ownership stays with the same unique_ptr, but its stored head pointer is updated.
    template <typename T>
    static void resetListHead(UniqueList<T>& owner, ListNode<T>* newHead)
    {
        owner.release();
        owner.reset(newHead);
    }
};
