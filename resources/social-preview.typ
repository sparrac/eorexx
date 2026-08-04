#set page(
  width: 1280pt,
  height: 640pt,
  margin: 40pt,
  fill: rgb("#0A192F"),
)

#set text(
  font: "Inter",
  fill: white,
)

#grid(
  columns: (300pt, 2pt, 1fr),
  column-gutter: 20pt,
  rows: (560pt,),

  // Logo
  [
    #align(center + horizon)[
      #image("eorexx.svg", width: 240pt)
    ]
  ],

  // Vertical separator
  [
    #align(center + horizon)[
      #rect(
        width: 2pt,
        height: 380pt,
        radius: 2pt,
        fill: rgb("#D0D7DE"),
      )
    ]
  ],

  // Right column
  [
    #box(
      width: 1fr,
      height: 380pt,
      align(top + left)[
        #v(128pt)

        #text(size: 200pt, weight: "extrabold", fill: rgb("#E6F1FF"))[
          #text(fill: rgb("#2EBE4F"))[eo]rexx
        ]

        #v(-200pt)
        #rect(
          width: 200pt,
          height: 3pt,
          radius: 2pt,
          fill: rgb("#2EBE4F")
        )

        #v(-20pt)
        #text(size: 32pt, fill: rgb("#D0D7DE"))[
          Experimental CLI for #text(fill: rgb("#2EBE4F"))[Open Object Rexx]
        ]
        
        #v(-20pt)
        
        #rect(
          fill: rgb("#112240"),
          inset: (x: 24pt, y: 16pt),
          radius: 8pt,
          stroke: 1pt + rgb("#233554")
        )[
          #set text(font: "Hack", size: 30pt)
          
          // Prompt '$' en verde, comandos en blanco/gris
          #text(fill: rgb("#8892B0"), weight: "bold")[>]
          #text(fill: rgb("#64FFDA"))[ seq 10 ]
          #text(fill: rgb("#8892B0"))[|]
          #text(fill: rgb("#2EBE4F"), weight: "bold")[ #text(fill: rgb("#D0D7DE"))[eo]rexx ]
          #text(fill: rgb("#8892B0"))[--each]
          #text(fill: rgb("#FFC66D"))["say line \*\* 2"]
        ]
      ]
    )

    #v(1fr)

    #h(1fr)
    #align(right)[
      #text(
        size: 25pt,
        fill: rgb("#D0D7DE")
      )[
        Apache-2.0 #text(fill: rgb("#2EBE4F"))[• ooRexx 5.x]
      ]
      #h(80pt)
    ]
    #v(80pt)
  ],
)
