use std::panic::{catch_unwind, AssertUnwindSafe};
use std::slice;
use taffy::prelude::*;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct NslTaffyNode {
    pub id: u32,
    pub parent_index: i32,
    pub display: u32,
    pub direction: u32,
    pub width: f32,
    pub height: f32,
    pub gap: f32,
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct NslTaffyLayout {
    pub id: u32,
    pub x: f32,
    pub y: f32,
    pub width: f32,
    pub height: f32,
}

fn create_node(
    index: usize,
    input: &[NslTaffyNode],
    tree: &mut TaffyTree<()>,
    created: &mut [Option<NodeId>],
    visiting: &mut [bool],
) -> Result<NodeId, i32> {
    if index >= input.len() || visiting[index] || created[index].is_some() {
        return Err(-3);
    }
    visiting[index] = true;
    let source = input[index];
    let mut children = Vec::new();
    for child_index in 0..input.len() {
        if input[child_index].parent_index == index as i32 {
            children.push(create_node(child_index, input, tree, created, visiting)?);
        }
    }
    let mut style = Style::default();
    style.display = if source.display == 1 { Display::Grid } else { Display::Flex };
    style.flex_direction = if source.direction == 1 { FlexDirection::Column } else { FlexDirection::Row };
    style.size.width = if source.width >= 0.0 { length(source.width) } else { auto() };
    style.size.height = if source.height >= 0.0 { length(source.height) } else { auto() };
    let gap = source.gap.max(0.0);
    style.gap = Size { width: length(gap), height: length(gap) };
    if source.display == 1 {
        style.grid_template_columns = vec![fr(1.0), fr(1.0)];
    }
    let node_id = if children.is_empty() {
        tree.new_leaf(style).map_err(|_| -4)?
    } else {
        tree.new_with_children(style, &children).map_err(|_| -4)?
    };
    visiting[index] = false;
    created[index] = Some(node_id);
    Ok(node_id)
}

#[no_mangle]
pub unsafe extern "C" fn nsl_taffy_compute(
    nodes: *const NslTaffyNode,
    node_count: usize,
    available_width: f32,
    available_height: f32,
    layouts: *mut NslTaffyLayout,
    layout_capacity: usize,
) -> i32 {
    if nodes.is_null() || layouts.is_null() || node_count == 0 || layout_capacity < node_count
        || !available_width.is_finite() || !available_height.is_finite()
        || available_width < 0.0 || available_height < 0.0 {
        return -1;
    }
    catch_unwind(AssertUnwindSafe(|| {
        let input = slice::from_raw_parts(nodes, node_count);
        let output = slice::from_raw_parts_mut(layouts, layout_capacity);
        let roots: Vec<usize> = input.iter().enumerate()
            .filter_map(|(i, node)| if node.parent_index < 0 { Some(i) } else { None })
            .collect();
        if roots.len() != 1 { return -2; }
        for node in input {
            if node.parent_index >= node_count as i32 || node.parent_index == 0 && roots[0] == 0 {
                if node.parent_index >= 0 && node.parent_index as usize >= node_count { return -2; }
            }
        }
        let mut tree: TaffyTree<()> = TaffyTree::new();
        let mut created = vec![None; node_count];
        let mut visiting = vec![false; node_count];
        let root_index = roots[0];
        let root = match create_node(root_index, input, &mut tree, &mut created, &mut visiting) {
            Ok(id) => id,
            Err(code) => return code,
        };
        if created.iter().any(Option::is_none) { return -5; }
        if tree.compute_layout(root, Size {
            width: AvailableSpace::Definite(available_width),
            height: AvailableSpace::Definite(available_height),
        }).is_err() {
            return -6;
        }
        for (index, node) in input.iter().enumerate() {
            let id = created[index].unwrap();
            let layout = match tree.layout(id) {
                Ok(value) => value,
                Err(_) => return -7,
            };
            output[index] = NslTaffyLayout {
                id: node.id,
                x: layout.location.x,
                y: layout.location.y,
                width: layout.size.width,
                height: layout.size.height,
            };
        }
        0
    })).unwrap_or(-99)
}
