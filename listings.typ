#let code-font = ("Consolas", "DejaVu Sans Mono", "Liberation Mono")
#let code-size = 10pt
// Колькасць знакаў Consolas 10 пт у полі шырынёй 165 мм.
#let columns = 85

#let format-listing(source) = {
  let trailing-comment = regex("^([ \\t]*)([^ \\t/\"'][^/\"']*?)[ \\t]+(//.*)$")
  source.split("\n").map(line => {
    let comment = line.match(trailing-comment)
    if comment == none { return line }

    let (indent, code, explanation) = comment.captures
    let compact = indent + code + " " + explanation
    if compact.clusters().len() <= columns { return compact }

    indent + explanation + "\n" + indent + code
  }).join("\n")
}

#let source-file(path) = {
  let filename = path.split("/").last()
  block(width: 100%, sticky: true, above: 8pt, below: 6pt,
    align(center, strong([Код файла #filename])),
  )
  block(width: 100%, breakable: true, above: 0pt, below: 6pt, {
    set par(first-line-indent: 0pt, justify: false, leading: 0.5em)
    raw(format-listing(read(path)), lang: "cpp", block: true)
  })
}

#show raw: set text(font: code-font, size: code-size)

#for path in (
  "src/constants.h",
  "src/exceptions.h",
  "src/validation.h",
  "src/Logger.h",
  "src/VectorContainer.h",
  "src/tree.h",
  "src/Algorithms.h",
  "src/Component.h",
  "src/Peripherals.h",
  "src/Internals.h",
  "src/ComponentFactory.h",
  "src/Command.h",
  "src/InventoryManager.h",
  "src/ConsoleUI.h",
) {
  source-file(path)
}
