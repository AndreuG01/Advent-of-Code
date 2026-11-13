use std::collections::{BTreeMap, BTreeSet};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

type Group<'a> = BTreeSet<&'a str>;
type Connections<'a> = BTreeMap<&'a str, Group<'a>>;

// Bron-Kerbosch builds every maximal group by extending the current one with
// candidates connected to all its members. Picking a pivot avoids trying
// candidates that would only lead to groups already found through the pivot.
fn bron_kerbosch<'a>(
    group: Group<'a>,
    mut candidates: Group<'a>,
    mut excluded: Group<'a>,
    connections: &Connections<'a>,
    cliques: &mut Vec<Group<'a>>,
) {
    if candidates.is_empty() && excluded.is_empty() {
        cliques.push(group);
        return;
    }
    let pivot = *candidates
        .union(&excluded)
        .max_by_key(|node| connections[*node].intersection(&candidates).count())
        .unwrap();
    let to_try: Vec<&str> = candidates.difference(&connections[pivot]).copied().collect();
    for node in to_try {
        let mut extended = group.clone();
        extended.insert(node);
        let next_candidates = candidates.intersection(&connections[node]).copied().collect();
        let next_excluded = excluded.intersection(&connections[node]).copied().collect();
        bron_kerbosch(extended, next_candidates, next_excluded, connections, cliques);
        candidates.remove(node);
        excluded.insert(node);
    }
}

fn main() {
    let file_content = read_text();

    let mut connections: Connections = BTreeMap::new();
    for line in file_content.lines() {
        let (a, b) = line.split_once('-').unwrap();
        connections.entry(a).or_default().insert(b);
        connections.entry(b).or_default().insert(a);
    }

    // For every computer, any two of its neighbours that are also connected to
    // each other form a triangle with it. Only looking at triangles in
    // alphabetical order removes the duplicates found from each of the three corners.
    let mut part_1_res = 0;
    for (computer, neighbours) in &connections {
        for a in neighbours {
            for b in neighbours {
                if computer < a && a < b && connections[a].contains(b) {
                    if [computer, a, b].iter().any(|name| name.starts_with('t')) {
                        part_1_res += 1;
                    }
                }
            }
        }
    }
    println!("Part 1 res: {}", part_1_res);

    // Part 2: the LAN party is the largest group where everyone is connected to
    // everyone else (the maximum clique)
    let computers: Group = connections.keys().copied().collect();
    let mut cliques = vec![];
    bron_kerbosch(BTreeSet::new(), computers, BTreeSet::new(), &connections, &mut cliques);
    let lan_party = cliques.iter().max_by_key(|clique| clique.len()).unwrap();

    let part_2_res: Vec<&str> = lan_party.iter().copied().collect();
    println!("Part 2 res: {}", part_2_res.join(","));
}
