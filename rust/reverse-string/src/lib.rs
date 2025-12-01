pub fn reverse(input: &str) -> String {
    let mut output = String::with_capacity(input.len());

    input.chars().rev().for_each(|c| output.push(c));

    output
}
