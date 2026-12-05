// UML class diagram in GOST style (matching reference layout).
// Usage: #import "drawings/classes.typ": diagram
//        #diagram()  or  #diagram(scale: 118%)

#let _row(body, align-to: left) = block(width: 100%, height: 13.50pt, inset: (x: 6.00pt), clip: true, align(align-to + horizon, body))
#let _member(t, is-static, is-abstract) = _row({
  set text(style: if is-abstract { "italic" } else { "normal" })
  if is-static { underline(t) } else { t }
})
#let _section(items) = block(width: 100%, inset: (y: 3.00pt), spacing: 0pt, {
  if items.len() == 0 { block(height: 13.50pt) }
  for (t, st, ab) in items { _member(t, st, ab) }
})
#let _class(x, y, cw, ch, stereo, name, is-abstract, attrs, methods) = place(dx: x, dy: y, block(
  width: cw, height: ch, stroke: 0.75pt + rgb("#000000"), fill: rgb("#ffffff"), radius: 0.00pt, clip: true, inset: 0.75pt,
  stack(
    block(width: 100%, fill: rgb("#ffffff"), inset: (y: 3.00pt), spacing: 0pt, {
      if stereo != none { _row(align-to: center, text(size: 8.25pt, stereo)) }
      _row(align-to: center, {
        text(size: 10.50pt, weight: "bold", style: if is-abstract { "italic" } else { "normal" }, name)
      })
    }),
    block(width: 100%, height: 0.75pt, fill: rgb("#000000")),
    _section(attrs),
    block(width: 100%, height: 0.75pt, fill: rgb("#000000")),
    _section(methods),
  ),
))
#let _corner(x, y, w, h, content) = place(dx: x, dy: y, block(
  width: w, height: h, stroke: (paint: rgb("#000000"), thickness: 0.75pt, dash: (4.50pt, 3.00pt)), fill: rgb("#ffffff"), clip: true, inset: (x: 4pt, y: 2pt),
  align(center + horizon, text(size: 8.25pt, content)),
))
#let _edge(..pts) = {
  let pts = pts.pos()
  for i in range(pts.len() - 1) {
    place(line(start: pts.at(i), end: pts.at(i + 1), stroke: (paint: rgb("#000000"), thickness: 0.75pt)))
  }
}
#let _inherit-head(x, y) = place(polygon(
  fill: white,
  stroke: 0.75pt + rgb("#000000"),
  (x, y),
  (x + 4.5pt, y + 9pt),
  (x - 4.5pt, y + 9pt),
))

#let diagram(scale: 100%) = {
  set text(font: ("Times New Roman", "Liberation Serif"), size: 9.75pt, fill: rgb("#000000"), lang: "be")
  set block(spacing: 0pt)
  let body = box(width: 1785pt, height: 905pt, {
    // =========================================================================
    // 1. EXCEPTION HIERARCHY (top-left)
    // =========================================================================
    _class(135pt, 15pt, 155pt, 78pt, "«struct»", "InventoryException", false, (), ())
    _class(10pt, 140pt, 120pt, 78pt, "«struct»", "FileException", false, (), ())
    _class(145pt, 140pt, 135pt, 78pt, "«struct»", "ValidationException", false, (), ())
    _class(295pt, 140pt, 130pt, 78pt, "«struct»", "NotFoundException", false, (), ())

    // Inheritance: Exceptions -> InventoryException (bottom center 212.5, 93)
    _edge((70pt, 140pt), (70pt, 117pt), (212.5pt, 117pt), (212.5pt, 93pt))
    _edge((212.5pt, 140pt), (212.5pt, 93pt))
    _edge((360pt, 140pt), (360pt, 117pt), (212.5pt, 117pt))
    _inherit-head(212.5pt, 93pt)

    // Services (mid-left, below exceptions)
    _class(10pt, 255pt, 220pt, 78pt, none, "ComponentFactory", false, (), (
      ("+ create(): std::unique_ptr<Component>", true, false),
    ))
    _class(245pt, 255pt, 180pt, 92pt, none, "Logger", false, (), (
      ("+ set_file(): void", true, false),
      ("+ set_role(): void", true, false),
      ("+ log(): void", true, false),
    ))

    // =========================================================================
    // 2. COMPONENT HIERARCHY (3 levels, center-left)
    // =========================================================================
    _class(465pt, 15pt, 225pt, 358pt, none, "Component", true, (
      ("# id_: int", false, false),
      ("# article_: std::string", false, false),
      ("# name_: std::string", false, false),
      ("# manufacturer_: std::string", false, false),
      ("# price_: double", false, false),
      ("# quantity_: int", false, false),
    ), (
      ("+ ~Component()", false, false),
      ("+ id(): int", false, false),
      ("+ article(): const std::string&", false, false),
      ("+ name(): const std::string&", false, false),
      ("+ manufacturer(): const std::string&", false, false),
      ("+ price(): double", false, false),
      ("+ quantity(): int", false, false),
      ("+ total(): double", false, false),
      ("+ category_id(): int {abstract}", false, true),
      ("+ category_name(): std::string {abstract}", false, true),
      ("+ department(): Department {abstract}", false, true),
      ("+ field_names(): std::vector<std::string>", false, false),
      ("+ set_field(): void", false, false),
      ("+ serialize(): void", false, false),
      ("+ deserialize(): void", false, false),
      ("+ print_header(): void", false, false),
      ("+ print_row(): void", false, false),
      ("+ clone(): std::unique_ptr<Component> {abstract}", false, true),
    ))

    _class(215pt, 430pt, 220pt, 174pt, none, "PeripheralDevice", false, (
      ("# connection_: std::string", false, false),
    ), (
      ("+ department(): Department", false, false),
      ("+ connection(): const std::string&", false, false),
      ("+ set_connection(): void", false, false),
      ("+ field_names(): std::vector<std::string>", false, false),
      ("+ set_field(): void", false, false),
      ("+ serialize(): void", false, false),
      ("+ deserialize(): void", false, false),
      ("+ print_header(): void", false, false),
      ("+ print_row(): void", false, false),
    ))

    _class(690pt, 430pt, 220pt, 174pt, none, "InternalHardware", false, (
      ("# tdp_: int", false, false),
    ), (
      ("+ department(): Department", false, false),
      ("+ tdp(): int", false, false),
      ("+ set_tdp(): void", false, false),
      ("+ field_names(): std::vector<std::string>", false, false),
      ("+ set_field(): void", false, false),
      ("+ serialize(): void", false, false),
      ("+ deserialize(): void", false, false),
      ("+ print_header(): void", false, false),
      ("+ print_row(): void", false, false),
    ))

    // Inheritance: PeripheralDevice & InternalHardware -> Component (bottom center 577.5, 373)
    _edge((325pt, 430pt), (325pt, 402pt), (577.5pt, 402pt), (577.5pt, 373pt))
    _edge((800pt, 430pt), (800pt, 402pt), (577.5pt, 402pt))
    _inherit-head(577.5pt, 373pt)

    // Level 3: 5 concrete components (y = 660, h = 200)
    _class(10pt, 660pt, 198pt, 200pt, none, "Mouse", false, (
      ("- dpi_: int", false, false),
    ), (
      ("+ dpi(): int", false, false),
      ("+ set_dpi(): void", false, false),
      ("+ category_id(): int", false, false),
      ("+ category_name(): std::string", false, false),
      ("+ field_names(): std::vector<std::string>", false, false),
      ("+ set_field(): void", false, false),
      ("+ serialize(): void", false, false),
      ("+ deserialize(): void", false, false),
      ("+ print_header(): void", false, false),
      ("+ print_row(): void", false, false),
      ("+ clone(): std::unique_ptr<Component>", false, false),
    ))

    _class(225pt, 660pt, 198pt, 200pt, none, "Keyboard", false, (
      ("- switch_type_: std::string", false, false),
    ), (
      ("+ switch_type(): const std::string&", false, false),
      ("+ set_switch_type(): void", false, false),
      ("+ category_id(): int", false, false),
      ("+ category_name(): std::string", false, false),
      ("+ field_names(): std::vector<std::string>", false, false),
      ("+ set_field(): void", false, false),
      ("+ serialize(): void", false, false),
      ("+ deserialize(): void", false, false),
      ("+ print_header(): void", false, false),
      ("+ print_row(): void", false, false),
      ("+ clone(): std::unique_ptr<Component>", false, false),
    ))

    _class(440pt, 660pt, 198pt, 200pt, none, "Monitor", false, (
      ("- refresh_rate_: int", false, false),
    ), (
      ("+ refresh_rate(): int", false, false),
      ("+ set_refresh_rate(): void", false, false),
      ("+ category_id(): int", false, false),
      ("+ category_name(): std::string", false, false),
      ("+ field_names(): std::vector<std::string>", false, false),
      ("+ set_field(): void", false, false),
      ("+ serialize(): void", false, false),
      ("+ deserialize(): void", false, false),
      ("+ print_header(): void", false, false),
      ("+ print_row(): void", false, false),
      ("+ clone(): std::unique_ptr<Component>", false, false),
    ))

    _class(675pt, 660pt, 198pt, 200pt, none, "Processor", false, (
      ("- clock_mhz_: int", false, false),
    ), (
      ("+ clock_mhz(): int", false, false),
      ("+ set_clock_mhz(): void", false, false),
      ("+ category_id(): int", false, false),
      ("+ category_name(): std::string", false, false),
      ("+ field_names(): std::vector<std::string>", false, false),
      ("+ set_field(): void", false, false),
      ("+ serialize(): void", false, false),
      ("+ deserialize(): void", false, false),
      ("+ print_header(): void", false, false),
      ("+ print_row(): void", false, false),
      ("+ clone(): std::unique_ptr<Component>", false, false),
    ))

    _class(890pt, 660pt, 198pt, 200pt, none, "RAM", false, (
      ("- capacity_gb_: int", false, false),
    ), (
      ("+ capacity_gb(): int", false, false),
      ("+ set_capacity_gb(): void", false, false),
      ("+ category_id(): int", false, false),
      ("+ category_name(): std::string", false, false),
      ("+ field_names(): std::vector<std::string>", false, false),
      ("+ set_field(): void", false, false),
      ("+ serialize(): void", false, false),
      ("+ deserialize(): void", false, false),
      ("+ print_header(): void", false, false),
      ("+ print_row(): void", false, false),
      ("+ clone(): std::unique_ptr<Component>", false, false),
    ))

    // Inheritance: Mouse, Keyboard, Monitor -> PeripheralDevice (bottom center 325, 604)
    _edge((109pt, 660pt), (109pt, 632pt), (325pt, 632pt), (325pt, 604pt))
    _edge((324pt, 660pt), (324pt, 632pt))
    _edge((539pt, 660pt), (539pt, 632pt), (325pt, 632pt))
    _inherit-head(325pt, 604pt)

    // Inheritance: Processor, RAM -> InternalHardware (bottom center 800, 604)
    _edge((774pt, 660pt), (774pt, 632pt), (800pt, 632pt), (800pt, 604pt))
    _edge((989pt, 660pt), (989pt, 632pt), (800pt, 632pt))
    _inherit-head(800pt, 604pt)

    // =========================================================================
    // 3. COMMAND HIERARCHY (top-right)
    // =========================================================================
    _class(1355pt, 15pt, 185pt, 106pt, none, "Command", true, (), (
      ("+ ~Command()", false, false),
      ("+ execute(): void {abstract}", false, true),
      ("+ undo(): void {abstract}", false, true),
      ("+ description(): std::string {abstract}", false, true),
    ))

    _class(1125pt, 165pt, 200pt, 134pt, none, "AddCommand", false, (
      ("- items_: Items&", false, false),
      ("- item_: std::unique_ptr<Component>", false, false),
      ("- article_: std::string", false, false),
    ), (
      ("+ AddCommand()", false, false),
      ("+ execute(): void", false, false),
      ("+ undo(): void", false, false),
      ("+ description(): std::string", false, false),
    ))

    _class(1345pt, 165pt, 205pt, 174pt, none, "EditCommand", false, (
      ("- items_: Items&", false, false),
      ("- index_: size_t", false, false),
      ("- field_: int", false, false),
      ("- value_: std::string", false, false),
      ("- article_: std::string", false, false),
      ("- old_: std::unique_ptr<Component>", false, false),
    ), (
      ("+ EditCommand()", false, false),
      ("+ execute(): void", false, false),
      ("+ undo(): void", false, false),
      ("+ description(): std::string", false, false),
    ))

    _class(1570pt, 165pt, 205pt, 148pt, none, "RemoveCommand", false, (
      ("- items_: Items&", false, false),
      ("- index_: size_t", false, false),
      ("- article_: std::string", false, false),
      ("- removed_: std::unique_ptr<Component>", false, false),
    ), (
      ("+ RemoveCommand()", false, false),
      ("+ execute(): void", false, false),
      ("+ undo(): void", false, false),
      ("+ description(): std::string", false, false),
    ))

    // Inheritance: AddCommand, EditCommand, RemoveCommand -> Command (bottom center 1447.5, 121)
    _edge((1225pt, 165pt), (1225pt, 143pt), (1447.5pt, 143pt), (1447.5pt, 121pt))
    _edge((1447.5pt, 165pt), (1447.5pt, 121pt))
    _edge((1672.5pt, 165pt), (1672.5pt, 143pt), (1447.5pt, 143pt))
    _inherit-head(1447.5pt, 121pt)

    // =========================================================================
    // 4. INVENTORY MANAGER & TEMPLATE CONTAINERS (bottom-right)
    // =========================================================================
    _class(1125pt, 385pt, 240pt, 512pt, none, "InventoryManager", false, (
      ("- dir_: std::string", false, false),
      ("- items_: Items", false, false),
      ("- categories_: std::map<int, CategoryInfo>", false, false),
      ("- history_: std::stack<std::unique_ptr<Command>>", false, false),
      ("- modified_: bool", false, false),
      ("- sku_tree_: BinaryTree<SkuRecord>", false, false),
    ), (
      ("- path(): std::string", false, false),
      ("- has_article(): bool", false, false),
      ("- index_of(): size_t", false, false),
      ("- push_done(): void", false, false),
      ("- rebuild_tree(): void", false, false),
      ("+ InventoryManager()", false, false),
      ("+ load_all(): size_t", false, false),
      ("+ save_all(): void", false, false),
      ("+ next_id(): int", false, false),
      ("+ categories(): const std::map<...>&", false, false),
      ("+ add(): void", false, false),
      ("+ remove(): void", false, false),
      ("+ edit(): void", false, false),
      ("+ undo(): void", false, false),
      ("+ find_by_article(): const Component&", false, false),
      ("+ find_by_article_bst(): const Component*", false, false),
      ("+ display_sku_tree(): void", false, false),
      ("+ all(): std::vector<const Component*>", false, false),
      ("+ filter_by_category(): std::vector<...>", false, false),
      ("+ filter_by_department(): std::vector<...>", false, false),
      ("+ filter_low_stock(): std::vector<...>", false, false),
      ("+ search_by_manufacturer(): std::vector<...>", false, false),
      ("+ search_by_name(): std::vector<...>", false, false),
      ("+ search_by_price(): std::vector<...>", false, false),
      ("+ sorted(): std::vector<const Component*>", false, false),
      ("+ write_report(): void", false, false),
      ("+ size(): size_t", false, false),
      ("+ can_undo(): bool", false, false),
      ("+ modified(): bool", false, false),
    ))

    _class(1390pt, 405pt, 180pt, 286pt, none, "BinaryTree", false, (
      ("- root: Node*", false, false),
      ("- count: int", false, false),
    ), (
      ("- copyNode(): Node*", false, false),
      ("- clearNode(): void", false, false),
      ("- insertNode(): Node*", false, false),
      ("- findMin(): Node*", false, false),
      ("- removeNode(): Node*", false, false),
      ("- findNode(): const Node*", false, false),
      ("+ BinaryTree()", false, false),
      ("+ ~BinaryTree()", false, false),
      ("+ operator=(): BinaryTree&", false, false),
      ("+ add(): bool", false, false),
      ("+ remove(): bool", false, false),
      ("+ find(): const T*", false, false),
      ("+ print(): void", false, false),
      ("+ clear(): void", false, false),
      ("+ size(): int", false, false),
      ("+ isEmpty(): bool", false, false),
    ))
    _corner(1515pt, 390pt, 65pt, 22pt, "T")

    _class(1595pt, 405pt, 180pt, 265pt, none, "VectorContainer", false, (
      ("- data_: T*", false, false),
      ("- size_: size_t", false, false),
      ("- cap_: size_t", false, false),
    ), (
      ("- reserve(): void", false, false),
      ("+ VectorContainer()", false, false),
      ("+ ~VectorContainer()", false, false),
      ("+ operator=(): VectorContainer&", false, false),
      ("+ push_back(): void", false, false),
      ("+ insert(): void", false, false),
      ("+ erase(): T", false, false),
      ("+ operator[](): T&", false, false),
      ("+ size(): size_t", false, false),
      ("+ empty(): bool", false, false),
      ("+ data(): T*", false, false),
      ("+ begin(): Iterator", false, false),
      ("+ end(): Iterator", false, false),
    ))
    _corner(1720pt, 390pt, 65pt, 22pt, "T")
  })
  layout(_ => {
    let m = measure(body)
    box(width: m.width * scale, height: m.height * scale, clip: true,
      place(top + left, std.scale(scale, origin: top + left, body)))
  })
}
