#include "kd_tree.h"
#include <iostream>
#include <stack>
#include <limits>
#include "statistics.h"

template <typename T, size_t Dim, typename ObjType>
AABB<T, Dim> calculateAABB(const std::vector<std::shared_ptr<ObjType>> &objects)
{
    if (objects.empty())
    {
        // Handle case where there are no triangles in the vector
        return AABB<T, Dim>(Vector<T, Dim>(0), Vector<T, Dim>(0));
    }

    // Initialize min and max to the first triangle's vertices
    AABB<T, Dim> firstAABB = objects[0]->getAABB();
    Vector<T, Dim> min = firstAABB.min;
    Vector<T, Dim> max = firstAABB.max;

    // Now iterate through the rest of the triangles, expanding min and max as needed
    for (size_t i = 1; i < objects.size(); ++i)
    {
        AABB<T, Dim> currentAABB = objects[i]->getAABB();
        for (size_t j = 0; j < Dim; ++j)
        {
            min[j] = std::min(min[j], currentAABB.min[j]);
            max[j] = std::max(max[j], currentAABB.max[j]);
        }
    }

    return AABB<T, Dim>(min, max);
}

template <typename F, size_t D, typename O>
std::ostream &operator<<(std::ostream &os, const KDTree<F, D, O> &tree)
{
    os << "KD-Tree Structure:" << std::endl;
    tree.printTree(os, tree.root.get(), 0);
    return os;
}

template <typename T, size_t Dim, typename ObjType>
void KDTree<T, Dim, ObjType>::printTree(std::ostream &os, const Node *node, size_t depth) const
{
    if (node == nullptr)
    {
        return;
    }

    // Print indentation for current depth
    for (size_t i = 0; i < depth; i++)
    {
        os << "  ";
    }

    // Print node information
    os << "Node at depth " << depth << std::endl;
    os << "  Split Axis: " << node->split_axis << std::endl;
    os << "  Split Point: ";
    for (size_t i = 0; i < Dim; i++)
    {
        os << node->split_point[i] << " ";
    }
    os << std::endl;
    os << "  Objects: " << node->objects.size() << std::endl;
    for (const auto &obj : node->objects)
    {
        os << "    Object: " << obj << std::endl;
    }

    // Recursively print left and right child nodes
    if (node->left != nullptr)
    {
        os << "  Left Child:" << std::endl;
        printTree(os, node->left.get(), depth + 1);
    }

    if (node->right != nullptr)
    {
        os << "  Right Child:" << std::endl;
        printTree(os, node->right.get(), depth + 1);
    }
}
template <typename T, size_t Dim, typename ObjType>
void KDTree<T, Dim, ObjType>::buildTree(std::vector<std::shared_ptr<ObjType>> &objects, size_t depth, std::unique_ptr<Node> &node)
{
    // Calculate bounding box for all objects in this node
    node->aabb = calculateAABB<T, Dim, ObjType>(objects);

    // Base case: Create leaf node if we have few enough objects
    if (objects.size() <= 10)
    {
        node->objects = objects;
        node->aabb_nodes = node->aabb;
        return;
    }

    // Choose split axis based on depth (round-robin through dimensions)
    size_t split_axis = depth % Dim;
    node->split_axis = split_axis;

    // Sort objects by centroid along the split axis and find median
    std::sort(objects.begin(), objects.end(),
              [split_axis](const std::shared_ptr<ObjType> &a, const std::shared_ptr<ObjType> &b)
              {
                  return a->getCentroid()[split_axis] < b->getCentroid()[split_axis];
              });

    size_t median_idx = objects.size() / 2;
    T split_value = objects[median_idx]->getCentroid()[split_axis];
    node->split_point = objects[median_idx]->getCentroid();

    // Partition objects into three groups: left, right, or straddling the split plane
    std::vector<std::shared_ptr<ObjType>> left_objs, right_objs, straddling_objs;
    for (const auto &obj : objects)
    {
        auto aabb = obj->getAABB();
        if (aabb.max[split_axis] < split_value)
        {
            left_objs.push_back(obj);
        }
        else if (aabb.min[split_axis] > split_value)
        {
            right_objs.push_back(obj);
        }
        else
        {
            straddling_objs.push_back(obj);
        }
    }

    // Store objects that straddle the split plane in this node
    node->objects = straddling_objs;
    node->aabb = calculateAABB<T, Dim, ObjType>(objects);
    node->aabb_nodes = calculateAABB<T, Dim, ObjType>(straddling_objs);

    // Recursively build left and right subtrees
    if (!left_objs.empty())
    {
        node->left = std::make_unique<Node>();
        statistic::stat.kd_tree_no_of_nodes_created++;
        buildTree(left_objs, depth + 1, node->left);
    }
    if (!right_objs.empty())
    {
        node->right = std::make_unique<Node>();
        statistic::stat.kd_tree_no_of_nodes_created++;
        buildTree(right_objs, depth + 1, node->right);
    }
}

template <typename T, size_t Dim, typename ObjType>
void KDTree<T, Dim, ObjType>::build(std::vector<std::shared_ptr<ObjType>> &objects, const std::string &strategy)
{
    all_objects = objects;
    root = std::make_unique<Node>();
    statistic::stat.kd_tree_no_of_nodes_created++;
    buildTree(all_objects, 0, root);
}

template <typename T, size_t Dim, typename ObjType>
ObjectIntersection<T, Dim, ObjType> KDTree<T, Dim, ObjType>::nearestIntersection(const Ray<T, Dim> &ray, const Node *node, ObjectIntersection<T, Dim, ObjType> best, bool stopOnFirstIntersection, int depth)
{
    // Skip empty or null nodes
    if (!node || node->objects.empty())
        return best;

    // Early exit if ray doesn't intersect this node's bounding box
    auto box_hit = node->aabb.intersects(ray, best.t);
    if (!box_hit.hit)
        return best;

    // Determine which side of the split plane the ray origin is on
    size_t split_axis = node->split_axis;
    T ray_origin_component = ray.get_origin()[split_axis];
    T split_value = node->split_point[split_axis];
    T ray_direction_component = ray.get_direction()[split_axis];

    // Determine near and far children based on ray origin
    Node* near_child = nullptr;
    Node* far_child = nullptr;
    bool check_far_child = false;

    if (ray_origin_component < split_value)
    {
        // Ray starts on the left side
        near_child = node->left.get();
        far_child = node->right.get();
        // Only check far (right) child if ray direction points right (positive direction)
        check_far_child = ray_direction_component > 0;
    }
    else
    {
        // Ray starts on the right side
        near_child = node->right.get();
        far_child = node->left.get();
        // Only check far (left) child if ray direction points left (negative direction)
        check_far_child = ray_direction_component < 0;
    }

    // Recursively check near child first
    if (near_child)
    {
        best = nearestIntersection(ray, near_child, best, stopOnFirstIntersection, depth + 1);
        if (stopOnFirstIntersection && best.hit)
            return best;

        // Second optimization: if we found an intersection in the near child,
        // check if it's still on the same side of the split plane as the ray origin
        if (best.hit && check_far_child)
        {
            // Calculate the intersection point's component along the split axis
            T intersection_component = ray.get_origin()[split_axis] + best.t * ray.get_direction()[split_axis];

            // If intersection is on the same side of split plane as ray origin (in near half),
            // we can skip the far child since any intersection there would be further away
            if (ray_origin_component < split_value)
            {
                // Ray started on left side, check if intersection is still on left
                if (intersection_component < split_value)
                    check_far_child = false;
            }
            else
            {
                // Ray started on right side, check if intersection is still on right
                if (intersection_component > split_value)
                    check_far_child = false;
            }
        }
    }

    // Only check far child if ray direction points towards it and no near intersection blocks it
    if (far_child && check_far_child)
    {
        best = nearestIntersection(ray, far_child, best, stopOnFirstIntersection, depth + 1);
        if (stopOnFirstIntersection && best.hit)
            return best;
    }

    // Check objects stored in this node (objects that straddle the split plane)
    best = SpatialStructure<T, Dim, ObjType>::bruteForceNearestIntersection(
        ray, node->objects, best, stopOnFirstIntersection);

    return best;
}

template <typename T, size_t Dim, typename ObjType>
ObjectIntersection<T, Dim, ObjType> KDTree<T, Dim, ObjType>::nearestIntersection(const Ray<T, Dim> &ray, ObjectIntersection<T, Dim, ObjType> best, bool stopOnFirstIntersection, int depth)
{
    // Public interface: start traversal from root node
    return nearestIntersection(ray, root.get(), best, stopOnFirstIntersection, depth);
}
